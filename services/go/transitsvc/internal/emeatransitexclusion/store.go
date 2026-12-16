// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitexclusion

import (
	"context"
	"database/sql"
	"fmt"
	"time"
)

// Store reads emea transit exclusion data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitExclusionByExclusionNo returns every emea transit exclusion matching the exclusion no.
func (s *Store) FindEmeaTransitExclusionByExclusionNo(ctx context.Context, exclusionNo string) ([]EmeaTransitExclusion, error) {
	const q = `SELECT exclusion_no, transit_ref, broker_ref, created_ts, insured_name, effective_date
		FROM qnm.emea_transit_exclusion WHERE exclusion_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, exclusionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitExclusionByExclusionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitExclusion
	for rows.Next() {
		var r EmeaTransitExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.TransitRef, &r.BrokerRef, &r.CreatedTs, &r.InsuredName, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitExclusionByCreatedTs returns every emea transit exclusion matching the created ts.
func (s *Store) FindEmeaTransitExclusionByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaTransitExclusion, error) {
	const q = `SELECT exclusion_no, transit_ref, broker_ref, created_ts, insured_name, effective_date
		FROM qnm.emea_transit_exclusion WHERE created_ts = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitExclusionByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitExclusion
	for rows.Next() {
		var r EmeaTransitExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.TransitRef, &r.BrokerRef, &r.CreatedTs, &r.InsuredName, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

