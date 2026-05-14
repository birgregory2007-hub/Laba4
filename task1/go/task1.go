package main

import (
    "fmt"
    "math"
)

const eps = 1e-4
const maxIter = 100

func f(x float64) float64 {
    return math.Sin(x+1) - x - 1
}

func df(x float64) float64 {
    return math.Cos(x+1) - 1
}

func phi(x float64) float64 {
    return math.Sin(x+1) - 1
}

func bisection(a, b float64) {
    fmt.Println("\n=== Метод половинного деления ===")
    fmt.Printf("%5s%15s%15s%15s\n", "n", "a", "b", "b-a")
    
    n := 0
    fa := f(a)
    
    for b-a > eps && n < maxIter {
        c := (a + b) / 2
        fc := f(c)
        fmt.Printf("%5d%15.6f%15.6f%15.6f\n", n, a, b, b-a)
        
        if fa*fc <= 0 {
            b = c
        } else {
            a = c
            fa = fc
        }
        n++
    }
    
    root := (a + b) / 2
    fmt.Printf("Корень: %.6f\nИтераций: %d\n", root, n)
}

func newton(x0 float64) {
    fmt.Println("\n=== Метод Ньютона ===")
    fmt.Printf("%5s%15s%15s%15s\n", "n", "x_n", "x_{n+1}", "|x_{n+1}-x_n|")
    
    n := 0
    x := x0
    delta := 0.0
    
    for {
        fx := f(x)
        dfx := df(x)
        xNew := x - fx/dfx
        delta = math.Abs(xNew - x)
        fmt.Printf("%5d%15.6f%15.6f%15.6f\n", n, x, xNew, delta)
        x = xNew
        n++
        if delta <= eps || n >= maxIter {
            break
        }
    }
    fmt.Printf("Корень: %.6f\nИтераций: %d\n", x, n)
}

func simpleIteration(x0 float64) {
    fmt.Println("\n=== Метод простых итераций ===")
    fmt.Printf("%5s%15s%15s%15s\n", "n", "x_n", "x_{n+1}", "|x_{n+1}-x_n|")
    
    n := 0
    x := x0
    delta := 0.0
    
    for {
        xNew := phi(x)
        delta = math.Abs(xNew - x)
        fmt.Printf("%5d%15.6f%15.6f%15.6f\n", n, x, xNew, delta)
        x = xNew
        n++
        if delta <= eps || n >= maxIter {
            break
        }
    }
    fmt.Printf("Корень: %.6f\nИтераций: %d\n", x, n)
}

func main() {
    fmt.Println("Корень на [-2, 0]:")
    bisection(-2.0, 0.0)
    newton(-1.5)
    simpleIteration(-1.5)
}
