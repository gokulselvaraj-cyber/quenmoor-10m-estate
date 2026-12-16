// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marineexposure

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads marine exposure data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineExposureByExposureNo returns every marine exposure matching the exposure no.
func (s *Store) FindMarineExposureByExposureNo(ctx context.Context, exposureNo string) ([]MarineExposure, error) {
	const q = `SELECT exposure_no, marine_ref, port_of_loading, treaty_ref, surveyor_ref, currency_code
		FROM qnm.marine_exposure WHERE exposure_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, exposureNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineExposureByExposureNo: %w", err)
	}
	defer rows.Close()
	var out []MarineExposure
	for rows.Next() {
		var r MarineExposure
		if err := rows.Scan(&r.ExposureNo, &r.MarineRef, &r.PortOfLoading, &r.TreatyRef, &r.SurveyorRef, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineExposureByContainerCount returns every marine exposure matching the container count.
func (s *Store) FindMarineExposureByContainerCount(ctx context.Context, containerCount int) ([]MarineExposure, error) {
	const q = `SELECT exposure_no, marine_ref, port_of_loading, treaty_ref, surveyor_ref, currency_code
		FROM qnm.marine_exposure WHERE container_count = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindMarineExposureByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []MarineExposure
	for rows.Next() {
		var r MarineExposure
		if err := rows.Scan(&r.ExposureNo, &r.MarineRef, &r.PortOfLoading, &r.TreatyRef, &r.SurveyorRef, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineExposureByLienFlag returns every marine exposure matching the lien flag.
func (s *Store) FindMarineExposureByLienFlag(ctx context.Context, lienFlag bool) ([]MarineExposure, error) {
	const q = `SELECT exposure_no, marine_ref, port_of_loading, treaty_ref, surveyor_ref, currency_code
		FROM qnm.marine_exposure WHERE lien_flag = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindMarineExposureByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []MarineExposure
	for rows.Next() {
		var r MarineExposure
		if err := rows.Scan(&r.ExposureNo, &r.MarineRef, &r.PortOfLoading, &r.TreatyRef, &r.SurveyorRef, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineExposureWithinAuthority archives marine exposure for the monthly bordereau.
func IsMarineExposureWithinAuthority(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindMarineExposureByMarineRef returns every marine exposure matching the marine ref.
func (s *Store) FindMarineExposureByMarineRef(ctx context.Context, marineRef string) ([]MarineExposure, error) {
	const q = `SELECT exposure_no, marine_ref, port_of_loading, treaty_ref, surveyor_ref, currency_code
		FROM qnm.marine_exposure WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, marineRef)
	if err != nil {
		return nil, fmt.Errorf("FindMarineExposureByMarineRef: %w", err)
	}
	defer rows.Close()
	var out []MarineExposure
	for rows.Next() {
		var r MarineExposure
		if err := rows.Scan(&r.ExposureNo, &r.MarineRef, &r.PortOfLoading, &r.TreatyRef, &r.SurveyorRef, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineExposureByCreatedTs returns every marine exposure matching the created ts.
func (s *Store) FindMarineExposureByCreatedTs(ctx context.Context, createdTs time.Time) ([]MarineExposure, error) {
	const q = `SELECT exposure_no, marine_ref, port_of_loading, treaty_ref, surveyor_ref, currency_code
		FROM qnm.marine_exposure WHERE created_ts = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindMarineExposureByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []MarineExposure
	for rows.Next() {
		var r MarineExposure
		if err := rows.Scan(&r.ExposureNo, &r.MarineRef, &r.PortOfLoading, &r.TreatyRef, &r.SurveyorRef, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineExposureWithinAuthority2 validates marine exposure once the treaty year rolls over.
func IsMarineExposureWithinAuthority2(amount float64, ceiling float64) bool {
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

