// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorevoyage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore voyage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreVoyageByVoyageNo returns every emea offshore voyage matching the voyage no.
func (s *Store) FindEmeaOffshoreVoyageByVoyageNo(ctx context.Context, voyageNo string) ([]EmeaOffshoreVoyage, error) {
	const q = `SELECT voyage_no, offshore_ref, effective_date, sum_insured, peril_code, surveyor_ref
		FROM qnm.emea_offshore_voyage WHERE voyage_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreVoyageByVoyageNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreVoyage
	for rows.Next() {
		var r EmeaOffshoreVoyage
		if err := rows.Scan(&r.VoyageNo, &r.OffshoreRef, &r.EffectiveDate, &r.SumInsured, &r.PerilCode, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreVoyageByContainerCount returns every emea offshore voyage matching the container count.
func (s *Store) FindEmeaOffshoreVoyageByContainerCount(ctx context.Context, containerCount int) ([]EmeaOffshoreVoyage, error) {
	const q = `SELECT voyage_no, offshore_ref, effective_date, sum_insured, peril_code, surveyor_ref
		FROM qnm.emea_offshore_voyage WHERE container_count = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreVoyageByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreVoyage
	for rows.Next() {
		var r EmeaOffshoreVoyage
		if err := rows.Scan(&r.VoyageNo, &r.OffshoreRef, &r.EffectiveDate, &r.SumInsured, &r.PerilCode, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreVoyageWithinLimit2 flags emea offshore voyage once the treaty year rolls over.
func IsEmeaOffshoreVoyageWithinLimit2(amount float64, ceiling float64) bool {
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

