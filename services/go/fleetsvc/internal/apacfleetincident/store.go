// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package apacfleetincident

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads apac fleet incident data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacFleetIncidentByIncidentNo returns every apac fleet incident matching the incident no.
func (s *Store) FindApacFleetIncidentByIncidentNo(ctx context.Context, incidentNo string) ([]ApacFleetIncident, error) {
	const q = `SELECT incident_no, fleet_ref, insured_name, sum_insured, tax_amount, port_of_discharge
		FROM qnm.apac_fleet_incident WHERE incident_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, incidentNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetIncidentByIncidentNo: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetIncident
	for rows.Next() {
		var r ApacFleetIncident
		if err := rows.Scan(&r.IncidentNo, &r.FleetRef, &r.InsuredName, &r.SumInsured, &r.TaxAmount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacFleetIncidentByCancelledFlag returns every apac fleet incident matching the cancelled flag.
func (s *Store) FindApacFleetIncidentByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]ApacFleetIncident, error) {
	const q = `SELECT incident_no, fleet_ref, insured_name, sum_insured, tax_amount, port_of_discharge
		FROM qnm.apac_fleet_incident WHERE cancelled_flag = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetIncidentByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetIncident
	for rows.Next() {
		var r ApacFleetIncident
		if err := rows.Scan(&r.IncidentNo, &r.FleetRef, &r.InsuredName, &r.SumInsured, &r.TaxAmount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacFleetIncidentBySettlementDate returns every apac fleet incident matching the settlement date.
func (s *Store) FindApacFleetIncidentBySettlementDate(ctx context.Context, settlementDate time.Time) ([]ApacFleetIncident, error) {
	const q = `SELECT incident_no, fleet_ref, insured_name, sum_insured, tax_amount, port_of_discharge
		FROM qnm.apac_fleet_incident WHERE settlement_date = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetIncidentBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetIncident
	for rows.Next() {
		var r ApacFleetIncident
		if err := rows.Scan(&r.IncidentNo, &r.FleetRef, &r.InsuredName, &r.SumInsured, &r.TaxAmount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacFleetIncidentWithinTolerance2 flags apac fleet incident ahead of the audit cut-off.
func IsApacFleetIncidentWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindApacFleetIncidentBySumInsured returns every apac fleet incident matching the sum insured.
func (s *Store) FindApacFleetIncidentBySumInsured(ctx context.Context, sumInsured float64) ([]ApacFleetIncident, error) {
	const q = `SELECT incident_no, fleet_ref, insured_name, sum_insured, tax_amount, port_of_discharge
		FROM qnm.apac_fleet_incident WHERE sum_insured = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetIncidentBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetIncident
	for rows.Next() {
		var r ApacFleetIncident
		if err := rows.Scan(&r.IncidentNo, &r.FleetRef, &r.InsuredName, &r.SumInsured, &r.TaxAmount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacFleetIncidentByFleetRef returns every apac fleet incident matching the fleet ref.
func (s *Store) FindApacFleetIncidentByFleetRef(ctx context.Context, fleetRef string) ([]ApacFleetIncident, error) {
	const q = `SELECT incident_no, fleet_ref, insured_name, sum_insured, tax_amount, port_of_discharge
		FROM qnm.apac_fleet_incident WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, fleetRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetIncidentByFleetRef: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetIncident
	for rows.Next() {
		var r ApacFleetIncident
		if err := rows.Scan(&r.IncidentNo, &r.FleetRef, &r.InsuredName, &r.SumInsured, &r.TaxAmount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacFleetIncidentByCancelledFlag2 returns every apac fleet incident matching the cancelled flag.
func (s *Store) FindApacFleetIncidentByCancelledFlag2(ctx context.Context, cancelledFlag bool) ([]ApacFleetIncident, error) {
	const q = `SELECT incident_no, fleet_ref, insured_name, sum_insured, tax_amount, port_of_discharge
		FROM qnm.apac_fleet_incident WHERE cancelled_flag = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetIncidentByCancelledFlag2: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetIncident
	for rows.Next() {
		var r ApacFleetIncident
		if err := rows.Scan(&r.IncidentNo, &r.FleetRef, &r.InsuredName, &r.SumInsured, &r.TaxAmount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacFleetIncidentByStatusCode returns every apac fleet incident matching the status code.
func (s *Store) FindApacFleetIncidentByStatusCode(ctx context.Context, statusCode string) ([]ApacFleetIncident, error) {
	const q = `SELECT incident_no, fleet_ref, insured_name, sum_insured, tax_amount, port_of_discharge
		FROM qnm.apac_fleet_incident WHERE status_code = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetIncidentByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetIncident
	for rows.Next() {
		var r ApacFleetIncident
		if err := rows.Scan(&r.IncidentNo, &r.FleetRef, &r.InsuredName, &r.SumInsured, &r.TaxAmount, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacFleetIncidentWithinAuthority extracts apac fleet incident once the treaty year rolls over.
func IsApacFleetIncidentWithinAuthority(amount float64, ceiling float64) bool {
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

