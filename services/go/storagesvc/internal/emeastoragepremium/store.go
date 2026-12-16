// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragepremium

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea storage premium data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStoragePremiumByPremiumNo returns every emea storage premium matching the premium no.
func (s *Store) FindEmeaStoragePremiumByPremiumNo(ctx context.Context, premiumNo string) ([]EmeaStoragePremium, error) {
	const q = `SELECT premium_no, storage_ref, country_code, gross_amount, insured_name, rate_pct
		FROM qnm.emea_storage_premium WHERE premium_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, premiumNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStoragePremiumByPremiumNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStoragePremium
	for rows.Next() {
		var r EmeaStoragePremium
		if err := rows.Scan(&r.PremiumNo, &r.StorageRef, &r.CountryCode, &r.GrossAmount, &r.InsuredName, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStoragePremiumWithinTolerance7 enriches emea storage premium for sanction screening.
func IsEmeaStoragePremiumWithinTolerance7(amount float64, ceiling float64) bool {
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

// FindEmeaStoragePremiumByPremiumNo2 returns every emea storage premium matching the premium no.
func (s *Store) FindEmeaStoragePremiumByPremiumNo2(ctx context.Context, premiumNo string) ([]EmeaStoragePremium, error) {
	const q = `SELECT premium_no, storage_ref, country_code, gross_amount, insured_name, rate_pct
		FROM qnm.emea_storage_premium WHERE premium_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, premiumNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStoragePremiumByPremiumNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaStoragePremium
	for rows.Next() {
		var r EmeaStoragePremium
		if err := rows.Scan(&r.PremiumNo, &r.StorageRef, &r.CountryCode, &r.GrossAmount, &r.InsuredName, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStoragePremiumByReserveAmount returns every emea storage premium matching the reserve amount.
func (s *Store) FindEmeaStoragePremiumByReserveAmount(ctx context.Context, reserveAmount float64) ([]EmeaStoragePremium, error) {
	const q = `SELECT premium_no, storage_ref, country_code, gross_amount, insured_name, rate_pct
		FROM qnm.emea_storage_premium WHERE reserve_amount = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStoragePremiumByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaStoragePremium
	for rows.Next() {
		var r EmeaStoragePremium
		if err := rows.Scan(&r.PremiumNo, &r.StorageRef, &r.CountryCode, &r.GrossAmount, &r.InsuredName, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStoragePremiumByPortOfDischarge returns every emea storage premium matching the port of discharge.
func (s *Store) FindEmeaStoragePremiumByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]EmeaStoragePremium, error) {
	const q = `SELECT premium_no, storage_ref, country_code, gross_amount, insured_name, rate_pct
		FROM qnm.emea_storage_premium WHERE port_of_discharge = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStoragePremiumByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []EmeaStoragePremium
	for rows.Next() {
		var r EmeaStoragePremium
		if err := rows.Scan(&r.PremiumNo, &r.StorageRef, &r.CountryCode, &r.GrossAmount, &r.InsuredName, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStoragePremiumByReserveAmount2 returns every emea storage premium matching the reserve amount.
func (s *Store) FindEmeaStoragePremiumByReserveAmount2(ctx context.Context, reserveAmount float64) ([]EmeaStoragePremium, error) {
	const q = `SELECT premium_no, storage_ref, country_code, gross_amount, insured_name, rate_pct
		FROM qnm.emea_storage_premium WHERE reserve_amount = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStoragePremiumByReserveAmount2: %w", err)
	}
	defer rows.Close()
	var out []EmeaStoragePremium
	for rows.Next() {
		var r EmeaStoragePremium
		if err := rows.Scan(&r.PremiumNo, &r.StorageRef, &r.CountryCode, &r.GrossAmount, &r.InsuredName, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStoragePremiumWithinAuthority2 validates emea storage premium for the monthly bordereau.
func IsEmeaStoragePremiumWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaStoragePremiumWithinLimit approves emea storage premium for the quarter-end accrual.
func IsEmeaStoragePremiumWithinLimit(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindEmeaStoragePremiumByReserveAmount3 returns every emea storage premium matching the reserve amount.
func (s *Store) FindEmeaStoragePremiumByReserveAmount3(ctx context.Context, reserveAmount float64) ([]EmeaStoragePremium, error) {
	const q = `SELECT premium_no, storage_ref, country_code, gross_amount, insured_name, rate_pct
		FROM qnm.emea_storage_premium WHERE reserve_amount = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStoragePremiumByReserveAmount3: %w", err)
	}
	defer rows.Close()
	var out []EmeaStoragePremium
	for rows.Next() {
		var r EmeaStoragePremium
		if err := rows.Scan(&r.PremiumNo, &r.StorageRef, &r.CountryCode, &r.GrossAmount, &r.InsuredName, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

