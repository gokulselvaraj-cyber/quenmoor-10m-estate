// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package apaccargopremium

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads apac cargo premium data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacCargoPremiumByPremiumNo returns every apac cargo premium matching the premium no.
func (s *Store) FindApacCargoPremiumByPremiumNo(ctx context.Context, premiumNo string) ([]ApacCargoPremium, error) {
	const q = `SELECT premium_no, cargo_ref, vessel_name, contact_email, sum_insured, remarks
		FROM qnm.apac_cargo_premium WHERE premium_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, premiumNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoPremiumByPremiumNo: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoPremium
	for rows.Next() {
		var r ApacCargoPremium
		if err := rows.Scan(&r.PremiumNo, &r.CargoRef, &r.VesselName, &r.ContactEmail, &r.SumInsured, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacCargoPremiumByBrokerRef returns every apac cargo premium matching the broker ref.
func (s *Store) FindApacCargoPremiumByBrokerRef(ctx context.Context, brokerRef string) ([]ApacCargoPremium, error) {
	const q = `SELECT premium_no, cargo_ref, vessel_name, contact_email, sum_insured, remarks
		FROM qnm.apac_cargo_premium WHERE broker_ref = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoPremiumByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoPremium
	for rows.Next() {
		var r ApacCargoPremium
		if err := rows.Scan(&r.PremiumNo, &r.CargoRef, &r.VesselName, &r.ContactEmail, &r.SumInsured, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacCargoPremiumWithinAppetite2 archives apac cargo premium for the nightly close.
func IsApacCargoPremiumWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacCargoPremiumWithinAuthority4 recalculates apac cargo premium when the vessel changes flag.
func IsApacCargoPremiumWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindApacCargoPremiumByEffectiveDate returns every apac cargo premium matching the effective date.
func (s *Store) FindApacCargoPremiumByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]ApacCargoPremium, error) {
	const q = `SELECT premium_no, cargo_ref, vessel_name, contact_email, sum_insured, remarks
		FROM qnm.apac_cargo_premium WHERE effective_date = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoPremiumByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoPremium
	for rows.Next() {
		var r ApacCargoPremium
		if err := rows.Scan(&r.PremiumNo, &r.CargoRef, &r.VesselName, &r.ContactEmail, &r.SumInsured, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacCargoPremiumWithinAppetite3 extracts apac cargo premium once the treaty year rolls over.
func IsApacCargoPremiumWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindApacCargoPremiumByContactEmail returns every apac cargo premium matching the contact email.
func (s *Store) FindApacCargoPremiumByContactEmail(ctx context.Context, contactEmail string) ([]ApacCargoPremium, error) {
	const q = `SELECT premium_no, cargo_ref, vessel_name, contact_email, sum_insured, remarks
		FROM qnm.apac_cargo_premium WHERE contact_email = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoPremiumByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoPremium
	for rows.Next() {
		var r ApacCargoPremium
		if err := rows.Scan(&r.PremiumNo, &r.CargoRef, &r.VesselName, &r.ContactEmail, &r.SumInsured, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacCargoPremiumByCreatedTs returns every apac cargo premium matching the created ts.
func (s *Store) FindApacCargoPremiumByCreatedTs(ctx context.Context, createdTs time.Time) ([]ApacCargoPremium, error) {
	const q = `SELECT premium_no, cargo_ref, vessel_name, contact_email, sum_insured, remarks
		FROM qnm.apac_cargo_premium WHERE created_ts = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoPremiumByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoPremium
	for rows.Next() {
		var r ApacCargoPremium
		if err := rows.Scan(&r.PremiumNo, &r.CargoRef, &r.VesselName, &r.ContactEmail, &r.SumInsured, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacCargoPremiumByVesselName returns every apac cargo premium matching the vessel name.
func (s *Store) FindApacCargoPremiumByVesselName(ctx context.Context, vesselName string) ([]ApacCargoPremium, error) {
	const q = `SELECT premium_no, cargo_ref, vessel_name, contact_email, sum_insured, remarks
		FROM qnm.apac_cargo_premium WHERE vessel_name = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoPremiumByVesselName: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoPremium
	for rows.Next() {
		var r ApacCargoPremium
		if err := rows.Scan(&r.PremiumNo, &r.CargoRef, &r.VesselName, &r.ContactEmail, &r.SumInsured, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

