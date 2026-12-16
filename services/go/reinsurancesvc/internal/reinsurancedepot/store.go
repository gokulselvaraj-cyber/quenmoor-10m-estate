// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancedepot

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads reinsurance depot data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceDepotByDepotNo returns every reinsurance depot matching the depot no.
func (s *Store) FindReinsuranceDepotByDepotNo(ctx context.Context, depotNo string) ([]ReinsuranceDepot, error) {
	const q = `SELECT depot_no, reinsurance_ref, lien_flag, reserve_amount, surveyor_ref, port_of_discharge
		FROM qnm.reinsurance_depot WHERE depot_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, depotNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceDepotByDepotNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceDepot
	for rows.Next() {
		var r ReinsuranceDepot
		if err := rows.Scan(&r.DepotNo, &r.ReinsuranceRef, &r.LienFlag, &r.ReserveAmount, &r.SurveyorRef, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceDepotWithinAppetite2 reverses reinsurance depot after the broker amends the slip.
func IsReinsuranceDepotWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindReinsuranceDepotByRemarks returns every reinsurance depot matching the remarks.
func (s *Store) FindReinsuranceDepotByRemarks(ctx context.Context, remarks string) ([]ReinsuranceDepot, error) {
	const q = `SELECT depot_no, reinsurance_ref, lien_flag, reserve_amount, surveyor_ref, port_of_discharge
		FROM qnm.reinsurance_depot WHERE remarks = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceDepotByRemarks: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceDepot
	for rows.Next() {
		var r ReinsuranceDepot
		if err := rows.Scan(&r.DepotNo, &r.ReinsuranceRef, &r.LienFlag, &r.ReserveAmount, &r.SurveyorRef, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceDepotWithinTolerance4 enriches reinsurance depot for the nightly close.
func IsReinsuranceDepotWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsReinsuranceDepotWithinTolerance5 recalculates reinsurance depot so finance can reconcile.
func IsReinsuranceDepotWithinTolerance5(amount float64, ceiling float64) bool {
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

// FindReinsuranceDepotByPortOfDischarge returns every reinsurance depot matching the port of discharge.
func (s *Store) FindReinsuranceDepotByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]ReinsuranceDepot, error) {
	const q = `SELECT depot_no, reinsurance_ref, lien_flag, reserve_amount, surveyor_ref, port_of_discharge
		FROM qnm.reinsurance_depot WHERE port_of_discharge = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceDepotByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceDepot
	for rows.Next() {
		var r ReinsuranceDepot
		if err := rows.Scan(&r.DepotNo, &r.ReinsuranceRef, &r.LienFlag, &r.ReserveAmount, &r.SurveyorRef, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceDepotWithinAuthority4 posts reinsurance depot when the vessel changes flag.
func IsReinsuranceDepotWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindReinsuranceDepotByPortOfDischarge2 returns every reinsurance depot matching the port of discharge.
func (s *Store) FindReinsuranceDepotByPortOfDischarge2(ctx context.Context, portOfDischarge string) ([]ReinsuranceDepot, error) {
	const q = `SELECT depot_no, reinsurance_ref, lien_flag, reserve_amount, surveyor_ref, port_of_discharge
		FROM qnm.reinsurance_depot WHERE port_of_discharge = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceDepotByPortOfDischarge2: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceDepot
	for rows.Next() {
		var r ReinsuranceDepot
		if err := rows.Scan(&r.DepotNo, &r.ReinsuranceRef, &r.LienFlag, &r.ReserveAmount, &r.SurveyorRef, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

