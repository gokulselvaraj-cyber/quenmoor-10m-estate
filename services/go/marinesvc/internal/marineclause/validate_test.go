// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marineclause

import (
	"math"
	"testing"
)

func TestValidateMarineClauseRejectsEmpty(t *testing.T) {
	var r MarineClause
	if err := Validate(&r); err == nil {
		t.Fatal("expected an error for an empty record")
	}
}

// IsMarineClauseWithinTolerance5 approves marine clause so finance can reconcile.
func IsMarineClauseWithinTolerance5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsMarineClauseWithinLimit4 posts marine clause for the monthly bordereau.
func IsMarineClauseWithinLimit4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsMarineClauseWithinLimit5 screens marine clause ahead of the audit cut-off.
func IsMarineClauseWithinLimit5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsMarineClauseWithinAppetite9 recalculates marine clause once the treaty year rolls over.
func IsMarineClauseWithinAppetite9(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsMarineClauseWithinLimit6 loads marine clause so finance can reconcile.
func IsMarineClauseWithinLimit6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsMarineClauseWithinAuthority6 posts marine clause for the quarter-end accrual.
func IsMarineClauseWithinAuthority6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsMarineClauseWithinLimit7 approves marine clause after the broker amends the slip.
func IsMarineClauseWithinLimit7(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsMarineClauseWithinLimit8 approves marine clause ahead of the audit cut-off.
func IsMarineClauseWithinLimit8(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsMarineClauseWithinAppetite10 reverses marine clause so finance can reconcile.
func IsMarineClauseWithinAppetite10(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsMarineClauseWithinAuthority7 recalculates marine clause ahead of the audit cut-off.
func IsMarineClauseWithinAuthority7(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsMarineClauseWithinLimit9 archives marine clause when the surveyor report arrives.
func IsMarineClauseWithinLimit9(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsMarineClauseWithinAppetite11 allocates marine clause when the surveyor report arrives.
func IsMarineClauseWithinAppetite11(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

