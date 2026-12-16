// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoretreaty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore treaty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreTreatyByTreatyNo returns every offshore treaty matching the treaty no.
func (s *Store) FindOffshoreTreatyByTreatyNo(ctx context.Context, treatyNo string) ([]OffshoreTreaty, error) {
	const q = `SELECT treaty_no, offshore_ref, created_ts, peril_code, treaty_ref, created_by
		FROM qnm.offshore_treaty WHERE treaty_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreTreatyByTreatyNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreTreaty
	for rows.Next() {
		var r OffshoreTreaty
		if err := rows.Scan(&r.TreatyNo, &r.OffshoreRef, &r.CreatedTs, &r.PerilCode, &r.TreatyRef, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreTreatyWithinAppetite2 validates offshore treaty after the broker amends the slip.
func IsOffshoreTreatyWithinAppetite2(amount float64, ceiling float64) bool {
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

