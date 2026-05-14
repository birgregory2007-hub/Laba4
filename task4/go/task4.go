package main

import "fmt"

type Ranking []int

func bordaCount(rankings []Ranking, candidates int) []int {
    scores := make([]int, candidates)
    for _, rank := range rankings {
        for pos, cand := range rank {
            scores[cand] += candidates - 1 - pos
        }
    }
    return scores
}

func beats(rankings []Ranking, a, b int) bool {
    wins := 0
    for _, rank := range rankings {
        posA := indexOf(rank, a)
        posB := indexOf(rank, b)
        if posA < posB {
            wins++
        }
    }
    return wins > len(rankings)-wins
}

func indexOf(slice []int, val int) int {
    for i, v := range slice {
        if v == val {
            return i
        }
    }
    return -1
}

func condorcetWinner(rankings []Ranking, candidates int) int {
    for c := 0; c < candidates; c++ {
        isWinner := true
        for other := 0; other < candidates; other++ {
            if other == c {
                continue
            }
            if !beats(rankings, c, other) {
                isWinner = false
                break
            }
        }
        if isWinner {
            return c
        }
    }
    return -1
}

func main() {
    rankings := []Ranking{}
    
    for i := 0; i < 5; i++ {
        rankings = append(rankings, Ranking{0, 1, 2})
    }
    for i := 0; i < 6; i++ {
        rankings = append(rankings, Ranking{1, 2, 0})
    }
    for i := 0; i < 4; i++ {
        rankings = append(rankings, Ranking{2, 0, 1})
    }
    rankings = append(rankings, Ranking{0, 2, 1})
    
    candidates := 3
    names := []string{"A", "B", "C"}
    
    scores := bordaCount(rankings, candidates)
    maxScore := -1
    bordaWinner := -1
    
    fmt.Println("Баллы Борда:")
    for i, s := range scores {
        fmt.Printf("%s: %d\n", names[i], s)
        if s > maxScore {
            maxScore = s
            bordaWinner = i
        }
    }
    fmt.Printf("Победитель по Борда: %s\n", names[bordaWinner])
    
    condWinner := condorcetWinner(rankings, candidates)
    if condWinner != -1 {
        fmt.Printf("Победитель по Кондорсе: %s\n", names[condWinner])
    } else {
        fmt.Println("Победитель по Кондорсе не определён (парадокс Кондорсе)")
    }
}
