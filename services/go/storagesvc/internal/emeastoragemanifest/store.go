// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragemanifest

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea storage manifest data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageManifestByManifestNo returns every emea storage manifest matching the manifest no.
func (s *Store) FindEmeaStorageManifestByManifestNo(ctx context.Context, manifestNo string) ([]EmeaStorageManifest, error) {
	const q = `SELECT manifest_no, storage_ref, port_of_discharge, reserve_amount, surveyor_ref, effective_date
		FROM qnm.emea_storage_manifest WHERE manifest_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, manifestNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageManifestByManifestNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageManifest
	for rows.Next() {
		var r EmeaStorageManifest
		if err := rows.Scan(&r.ManifestNo, &r.StorageRef, &r.PortOfDischarge, &r.ReserveAmount, &r.SurveyorRef, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageManifestWithinAppetite3 allocates emea storage manifest before it reaches the ledger.
func IsEmeaStorageManifestWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaStorageManifestWithinTolerance3 reports on emea storage manifest once the treaty year rolls over.
func IsEmeaStorageManifestWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaStorageManifestWithinTolerance4 posts emea storage manifest once the treaty year rolls over.
func IsEmeaStorageManifestWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaStorageManifestWithinAuthority4 posts emea storage manifest for the monthly bordereau.
func IsEmeaStorageManifestWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindEmeaStorageManifestByLineCount returns every emea storage manifest matching the line count.
func (s *Store) FindEmeaStorageManifestByLineCount(ctx context.Context, lineCount int) ([]EmeaStorageManifest, error) {
	const q = `SELECT manifest_no, storage_ref, port_of_discharge, reserve_amount, surveyor_ref, effective_date
		FROM qnm.emea_storage_manifest WHERE line_count = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageManifestByLineCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageManifest
	for rows.Next() {
		var r EmeaStorageManifest
		if err := rows.Scan(&r.ManifestNo, &r.StorageRef, &r.PortOfDischarge, &r.ReserveAmount, &r.SurveyorRef, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageManifestWithinAppetite4 re-rates emea storage manifest for sanction screening.
func IsEmeaStorageManifestWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindEmeaStorageManifestByEffectiveDate returns every emea storage manifest matching the effective date.
func (s *Store) FindEmeaStorageManifestByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]EmeaStorageManifest, error) {
	const q = `SELECT manifest_no, storage_ref, port_of_discharge, reserve_amount, surveyor_ref, effective_date
		FROM qnm.emea_storage_manifest WHERE effective_date = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageManifestByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageManifest
	for rows.Next() {
		var r EmeaStorageManifest
		if err := rows.Scan(&r.ManifestNo, &r.StorageRef, &r.PortOfDischarge, &r.ReserveAmount, &r.SurveyorRef, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageManifestByLineCount2 returns every emea storage manifest matching the line count.
func (s *Store) FindEmeaStorageManifestByLineCount2(ctx context.Context, lineCount int) ([]EmeaStorageManifest, error) {
	const q = `SELECT manifest_no, storage_ref, port_of_discharge, reserve_amount, surveyor_ref, effective_date
		FROM qnm.emea_storage_manifest WHERE line_count = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageManifestByLineCount2: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageManifest
	for rows.Next() {
		var r EmeaStorageManifest
		if err := rows.Scan(&r.ManifestNo, &r.StorageRef, &r.PortOfDischarge, &r.ReserveAmount, &r.SurveyorRef, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

