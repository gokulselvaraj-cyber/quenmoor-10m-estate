// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorepremium

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore premium data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshorePremiumByPremiumNo returns every offshore premium matching the premium no.
func (s *Store) FindOffshorePremiumByPremiumNo(ctx context.Context, premiumNo string) ([]OffshorePremium, error) {
	const q = `SELECT premium_no, offshore_ref, status_code, contact_email, broker_ref, gross_amount
		FROM qnm.offshore_premium WHERE premium_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, premiumNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshorePremiumByPremiumNo: %w", err)
	}
	defer rows.Close()
	var out []OffshorePremium
	for rows.Next() {
		var r OffshorePremium
		if err := rows.Scan(&r.PremiumNo, &r.OffshoreRef, &r.StatusCode, &r.ContactEmail, &r.BrokerRef, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshorePremiumWithinTolerance enriches offshore premium before it reaches the ledger.
func IsOffshorePremiumWithinTolerance(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsOffshorePremiumWithinAppetite2 reverses offshore premium once the treaty year rolls over.
func IsOffshorePremiumWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

