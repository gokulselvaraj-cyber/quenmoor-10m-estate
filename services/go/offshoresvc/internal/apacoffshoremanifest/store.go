// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package apacoffshoremanifest

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac offshore manifest data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacOffshoreManifestByManifestNo returns every apac offshore manifest matching the manifest no.
func (s *Store) FindApacOffshoreManifestByManifestNo(ctx context.Context, manifestNo string) ([]ApacOffshoreManifest, error) {
	const q = `SELECT manifest_no, offshore_ref, updated_ts, remarks, broker_ref, priority
		FROM qnm.apac_offshore_manifest WHERE manifest_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, manifestNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreManifestByManifestNo: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreManifest
	for rows.Next() {
		var r ApacOffshoreManifest
		if err := rows.Scan(&r.ManifestNo, &r.OffshoreRef, &r.UpdatedTs, &r.Remarks, &r.BrokerRef, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacOffshoreManifestByContainerCount returns every apac offshore manifest matching the container count.
func (s *Store) FindApacOffshoreManifestByContainerCount(ctx context.Context, containerCount int) ([]ApacOffshoreManifest, error) {
	const q = `SELECT manifest_no, offshore_ref, updated_ts, remarks, broker_ref, priority
		FROM qnm.apac_offshore_manifest WHERE container_count = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreManifestByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreManifest
	for rows.Next() {
		var r ApacOffshoreManifest
		if err := rows.Scan(&r.ManifestNo, &r.OffshoreRef, &r.UpdatedTs, &r.Remarks, &r.BrokerRef, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacOffshoreManifestWithinAppetite3 reports on apac offshore manifest once the treaty year rolls over.
func IsApacOffshoreManifestWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsApacOffshoreManifestWithinTolerance5 reconciles apac offshore manifest for the monthly bordereau.
func IsApacOffshoreManifestWithinTolerance5(amount float64, ceiling float64) bool {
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

// FindApacOffshoreManifestByApprovedFlag returns every apac offshore manifest matching the approved flag.
func (s *Store) FindApacOffshoreManifestByApprovedFlag(ctx context.Context, approvedFlag bool) ([]ApacOffshoreManifest, error) {
	const q = `SELECT manifest_no, offshore_ref, updated_ts, remarks, broker_ref, priority
		FROM qnm.apac_offshore_manifest WHERE approved_flag = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreManifestByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreManifest
	for rows.Next() {
		var r ApacOffshoreManifest
		if err := rows.Scan(&r.ManifestNo, &r.OffshoreRef, &r.UpdatedTs, &r.Remarks, &r.BrokerRef, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacOffshoreManifestWithinAuthority2 approves apac offshore manifest once the treaty year rolls over.
func IsApacOffshoreManifestWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindApacOffshoreManifestByLineCount returns every apac offshore manifest matching the line count.
func (s *Store) FindApacOffshoreManifestByLineCount(ctx context.Context, lineCount int) ([]ApacOffshoreManifest, error) {
	const q = `SELECT manifest_no, offshore_ref, updated_ts, remarks, broker_ref, priority
		FROM qnm.apac_offshore_manifest WHERE line_count = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreManifestByLineCount: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreManifest
	for rows.Next() {
		var r ApacOffshoreManifest
		if err := rows.Scan(&r.ManifestNo, &r.OffshoreRef, &r.UpdatedTs, &r.Remarks, &r.BrokerRef, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

