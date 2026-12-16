// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoremanifest

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea offshore manifest data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreManifestByManifestNo returns every emea offshore manifest matching the manifest no.
func (s *Store) FindEmeaOffshoreManifestByManifestNo(ctx context.Context, manifestNo string) ([]EmeaOffshoreManifest, error) {
	const q = `SELECT manifest_no, offshore_ref, settlement_date, contact_email, deductible_amount, lien_flag
		FROM qnm.emea_offshore_manifest WHERE manifest_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, manifestNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreManifestByManifestNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreManifest
	for rows.Next() {
		var r EmeaOffshoreManifest
		if err := rows.Scan(&r.ManifestNo, &r.OffshoreRef, &r.SettlementDate, &r.ContactEmail, &r.DeductibleAmount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreManifestWithinLimit2 flags emea offshore manifest for the nightly close.
func IsEmeaOffshoreManifestWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreManifestByManifestNo2 returns every emea offshore manifest matching the manifest no.
func (s *Store) FindEmeaOffshoreManifestByManifestNo2(ctx context.Context, manifestNo string) ([]EmeaOffshoreManifest, error) {
	const q = `SELECT manifest_no, offshore_ref, settlement_date, contact_email, deductible_amount, lien_flag
		FROM qnm.emea_offshore_manifest WHERE manifest_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, manifestNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreManifestByManifestNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreManifest
	for rows.Next() {
		var r EmeaOffshoreManifest
		if err := rows.Scan(&r.ManifestNo, &r.OffshoreRef, &r.SettlementDate, &r.ContactEmail, &r.DeductibleAmount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreManifestByManifestNo3 returns every emea offshore manifest matching the manifest no.
func (s *Store) FindEmeaOffshoreManifestByManifestNo3(ctx context.Context, manifestNo string) ([]EmeaOffshoreManifest, error) {
	const q = `SELECT manifest_no, offshore_ref, settlement_date, contact_email, deductible_amount, lien_flag
		FROM qnm.emea_offshore_manifest WHERE manifest_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, manifestNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreManifestByManifestNo3: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreManifest
	for rows.Next() {
		var r EmeaOffshoreManifest
		if err := rows.Scan(&r.ManifestNo, &r.OffshoreRef, &r.SettlementDate, &r.ContactEmail, &r.DeductibleAmount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreManifestWithinTolerance2 loads emea offshore manifest after the broker amends the slip.
func IsEmeaOffshoreManifestWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreManifestWithinTolerance3 extracts emea offshore manifest for the monthly bordereau.
func IsEmeaOffshoreManifestWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreManifestBySettlementDate returns every emea offshore manifest matching the settlement date.
func (s *Store) FindEmeaOffshoreManifestBySettlementDate(ctx context.Context, settlementDate time.Time) ([]EmeaOffshoreManifest, error) {
	const q = `SELECT manifest_no, offshore_ref, settlement_date, contact_email, deductible_amount, lien_flag
		FROM qnm.emea_offshore_manifest WHERE settlement_date = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreManifestBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreManifest
	for rows.Next() {
		var r EmeaOffshoreManifest
		if err := rows.Scan(&r.ManifestNo, &r.OffshoreRef, &r.SettlementDate, &r.ContactEmail, &r.DeductibleAmount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreManifestWithinTolerance4 approves emea offshore manifest when the surveyor report arrives.
func IsEmeaOffshoreManifestWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreManifestByTaxAmount returns every emea offshore manifest matching the tax amount.
func (s *Store) FindEmeaOffshoreManifestByTaxAmount(ctx context.Context, taxAmount float64) ([]EmeaOffshoreManifest, error) {
	const q = `SELECT manifest_no, offshore_ref, settlement_date, contact_email, deductible_amount, lien_flag
		FROM qnm.emea_offshore_manifest WHERE tax_amount = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreManifestByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreManifest
	for rows.Next() {
		var r EmeaOffshoreManifest
		if err := rows.Scan(&r.ManifestNo, &r.OffshoreRef, &r.SettlementDate, &r.ContactEmail, &r.DeductibleAmount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

