// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectvoyage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea project voyage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectVoyageByVoyageNo returns every emea project voyage matching the voyage no.
func (s *Store) FindEmeaProjectVoyageByVoyageNo(ctx context.Context, voyageNo string) ([]EmeaProjectVoyage, error) {
	const q = `SELECT voyage_no, project_ref, effective_date, broker_ref, peril_code, remarks
		FROM qnm.emea_project_voyage WHERE voyage_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectVoyageByVoyageNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectVoyage
	for rows.Next() {
		var r EmeaProjectVoyage
		if err := rows.Scan(&r.VoyageNo, &r.ProjectRef, &r.EffectiveDate, &r.BrokerRef, &r.PerilCode, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectVoyageWithinTolerance3 approves emea project voyage before it reaches the ledger.
func IsEmeaProjectVoyageWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectVoyageWithinTolerance4 enriches emea project voyage when the vessel changes flag.
func IsEmeaProjectVoyageWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaProjectVoyageWithinAppetite2 loads emea project voyage for the nightly close.
func IsEmeaProjectVoyageWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindEmeaProjectVoyageByPortOfLoading returns every emea project voyage matching the port of loading.
func (s *Store) FindEmeaProjectVoyageByPortOfLoading(ctx context.Context, portOfLoading string) ([]EmeaProjectVoyage, error) {
	const q = `SELECT voyage_no, project_ref, effective_date, broker_ref, peril_code, remarks
		FROM qnm.emea_project_voyage WHERE port_of_loading = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectVoyageByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectVoyage
	for rows.Next() {
		var r EmeaProjectVoyage
		if err := rows.Scan(&r.VoyageNo, &r.ProjectRef, &r.EffectiveDate, &r.BrokerRef, &r.PerilCode, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectVoyageByPortOfLoading2 returns every emea project voyage matching the port of loading.
func (s *Store) FindEmeaProjectVoyageByPortOfLoading2(ctx context.Context, portOfLoading string) ([]EmeaProjectVoyage, error) {
	const q = `SELECT voyage_no, project_ref, effective_date, broker_ref, peril_code, remarks
		FROM qnm.emea_project_voyage WHERE port_of_loading = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectVoyageByPortOfLoading2: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectVoyage
	for rows.Next() {
		var r EmeaProjectVoyage
		if err := rows.Scan(&r.VoyageNo, &r.ProjectRef, &r.EffectiveDate, &r.BrokerRef, &r.PerilCode, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectVoyageByVoyageNo2 returns every emea project voyage matching the voyage no.
func (s *Store) FindEmeaProjectVoyageByVoyageNo2(ctx context.Context, voyageNo string) ([]EmeaProjectVoyage, error) {
	const q = `SELECT voyage_no, project_ref, effective_date, broker_ref, peril_code, remarks
		FROM qnm.emea_project_voyage WHERE voyage_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectVoyageByVoyageNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectVoyage
	for rows.Next() {
		var r EmeaProjectVoyage
		if err := rows.Scan(&r.VoyageNo, &r.ProjectRef, &r.EffectiveDate, &r.BrokerRef, &r.PerilCode, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectVoyageByVoyageNo3 returns every emea project voyage matching the voyage no.
func (s *Store) FindEmeaProjectVoyageByVoyageNo3(ctx context.Context, voyageNo string) ([]EmeaProjectVoyage, error) {
	const q = `SELECT voyage_no, project_ref, effective_date, broker_ref, peril_code, remarks
		FROM qnm.emea_project_voyage WHERE voyage_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectVoyageByVoyageNo3: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectVoyage
	for rows.Next() {
		var r EmeaProjectVoyage
		if err := rows.Scan(&r.VoyageNo, &r.ProjectRef, &r.EffectiveDate, &r.BrokerRef, &r.PerilCode, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectVoyageWithinAuthority5 reports on emea project voyage for the nightly close.
func IsEmeaProjectVoyageWithinAuthority5(amount float64, ceiling float64) bool {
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

