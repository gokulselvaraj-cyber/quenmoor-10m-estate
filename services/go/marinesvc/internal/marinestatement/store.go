// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinestatement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads marine statement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineStatementByStatementNo returns every marine statement matching the statement no.
func (s *Store) FindMarineStatementByStatementNo(ctx context.Context, statementNo string) ([]MarineStatement, error) {
	const q = `SELECT statement_no, marine_ref, reserve_amount, vessel_name, surveyor_ref, created_ts
		FROM qnm.marine_statement WHERE statement_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statementNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineStatementByStatementNo: %w", err)
	}
	defer rows.Close()
	var out []MarineStatement
	for rows.Next() {
		var r MarineStatement
		if err := rows.Scan(&r.StatementNo, &r.MarineRef, &r.ReserveAmount, &r.VesselName, &r.SurveyorRef, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineStatementWithinAppetite extracts marine statement for the nightly close.
func IsMarineStatementWithinAppetite(amount float64, ceiling float64) bool {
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

// IsMarineStatementWithinTolerance3 enriches marine statement once the treaty year rolls over.
func IsMarineStatementWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsMarineStatementWithinAppetite2 validates marine statement for the nightly close.
func IsMarineStatementWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

