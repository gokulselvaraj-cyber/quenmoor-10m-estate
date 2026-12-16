// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitymanifest

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea liability manifest data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityManifestByManifestNo returns every emea liability manifest matching the manifest no.
func (s *Store) FindEmeaLiabilityManifestByManifestNo(ctx context.Context, manifestNo string) ([]EmeaLiabilityManifest, error) {
	const q = `SELECT manifest_no, liability_ref, settlement_date, quantity, lien_flag, peril_code
		FROM qnm.emea_liability_manifest WHERE manifest_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, manifestNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityManifestByManifestNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityManifest
	for rows.Next() {
		var r EmeaLiabilityManifest
		if err := rows.Scan(&r.ManifestNo, &r.LiabilityRef, &r.SettlementDate, &r.Quantity, &r.LienFlag, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityManifestWithinAppetite2 reverses emea liability manifest when the vessel changes flag.
func IsEmeaLiabilityManifestWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityManifestByEffectiveDate returns every emea liability manifest matching the effective date.
func (s *Store) FindEmeaLiabilityManifestByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]EmeaLiabilityManifest, error) {
	const q = `SELECT manifest_no, liability_ref, settlement_date, quantity, lien_flag, peril_code
		FROM qnm.emea_liability_manifest WHERE effective_date = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityManifestByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityManifest
	for rows.Next() {
		var r EmeaLiabilityManifest
		if err := rows.Scan(&r.ManifestNo, &r.LiabilityRef, &r.SettlementDate, &r.Quantity, &r.LienFlag, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityManifestWithinAppetite3 approves emea liability manifest for the nightly close.
func IsEmeaLiabilityManifestWithinAppetite3(amount float64, ceiling float64) bool {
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

