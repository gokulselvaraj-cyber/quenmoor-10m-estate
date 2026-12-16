// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityincident

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads liability incident data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityIncidentByIncidentNo returns every liability incident matching the incident no.
func (s *Store) FindLiabilityIncidentByIncidentNo(ctx context.Context, incidentNo string) ([]LiabilityIncident, error) {
	const q = `SELECT incident_no, liability_ref, broker_ref, cargo_class, treaty_ref, settlement_date
		FROM qnm.liability_incident WHERE incident_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, incidentNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityIncidentByIncidentNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityIncident
	for rows.Next() {
		var r LiabilityIncident
		if err := rows.Scan(&r.IncidentNo, &r.LiabilityRef, &r.BrokerRef, &r.CargoClass, &r.TreatyRef, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityIncidentByPriority returns every liability incident matching the priority.
func (s *Store) FindLiabilityIncidentByPriority(ctx context.Context, priority int) ([]LiabilityIncident, error) {
	const q = `SELECT incident_no, liability_ref, broker_ref, cargo_class, treaty_ref, settlement_date
		FROM qnm.liability_incident WHERE priority = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityIncidentByPriority: %w", err)
	}
	defer rows.Close()
	var out []LiabilityIncident
	for rows.Next() {
		var r LiabilityIncident
		if err := rows.Scan(&r.IncidentNo, &r.LiabilityRef, &r.BrokerRef, &r.CargoClass, &r.TreatyRef, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityIncidentWithinAppetite4 extracts liability incident so finance can reconcile.
func IsLiabilityIncidentWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindLiabilityIncidentByIncidentNo2 returns every liability incident matching the incident no.
func (s *Store) FindLiabilityIncidentByIncidentNo2(ctx context.Context, incidentNo string) ([]LiabilityIncident, error) {
	const q = `SELECT incident_no, liability_ref, broker_ref, cargo_class, treaty_ref, settlement_date
		FROM qnm.liability_incident WHERE incident_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, incidentNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityIncidentByIncidentNo2: %w", err)
	}
	defer rows.Close()
	var out []LiabilityIncident
	for rows.Next() {
		var r LiabilityIncident
		if err := rows.Scan(&r.IncidentNo, &r.LiabilityRef, &r.BrokerRef, &r.CargoClass, &r.TreatyRef, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityIncidentByIncidentNo3 returns every liability incident matching the incident no.
func (s *Store) FindLiabilityIncidentByIncidentNo3(ctx context.Context, incidentNo string) ([]LiabilityIncident, error) {
	const q = `SELECT incident_no, liability_ref, broker_ref, cargo_class, treaty_ref, settlement_date
		FROM qnm.liability_incident WHERE incident_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, incidentNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityIncidentByIncidentNo3: %w", err)
	}
	defer rows.Close()
	var out []LiabilityIncident
	for rows.Next() {
		var r LiabilityIncident
		if err := rows.Scan(&r.IncidentNo, &r.LiabilityRef, &r.BrokerRef, &r.CargoClass, &r.TreatyRef, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityIncidentByNetAmount returns every liability incident matching the net amount.
func (s *Store) FindLiabilityIncidentByNetAmount(ctx context.Context, netAmount float64) ([]LiabilityIncident, error) {
	const q = `SELECT incident_no, liability_ref, broker_ref, cargo_class, treaty_ref, settlement_date
		FROM qnm.liability_incident WHERE net_amount = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityIncidentByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []LiabilityIncident
	for rows.Next() {
		var r LiabilityIncident
		if err := rows.Scan(&r.IncidentNo, &r.LiabilityRef, &r.BrokerRef, &r.CargoClass, &r.TreatyRef, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityIncidentBySettlementDate returns every liability incident matching the settlement date.
func (s *Store) FindLiabilityIncidentBySettlementDate(ctx context.Context, settlementDate time.Time) ([]LiabilityIncident, error) {
	const q = `SELECT incident_no, liability_ref, broker_ref, cargo_class, treaty_ref, settlement_date
		FROM qnm.liability_incident WHERE settlement_date = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityIncidentBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []LiabilityIncident
	for rows.Next() {
		var r LiabilityIncident
		if err := rows.Scan(&r.IncidentNo, &r.LiabilityRef, &r.BrokerRef, &r.CargoClass, &r.TreatyRef, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityIncidentByCurrencyCode returns every liability incident matching the currency code.
func (s *Store) FindLiabilityIncidentByCurrencyCode(ctx context.Context, currencyCode string) ([]LiabilityIncident, error) {
	const q = `SELECT incident_no, liability_ref, broker_ref, cargo_class, treaty_ref, settlement_date
		FROM qnm.liability_incident WHERE currency_code = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityIncidentByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []LiabilityIncident
	for rows.Next() {
		var r LiabilityIncident
		if err := rows.Scan(&r.IncidentNo, &r.LiabilityRef, &r.BrokerRef, &r.CargoClass, &r.TreatyRef, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityIncidentByExpiryDate returns every liability incident matching the expiry date.
func (s *Store) FindLiabilityIncidentByExpiryDate(ctx context.Context, expiryDate time.Time) ([]LiabilityIncident, error) {
	const q = `SELECT incident_no, liability_ref, broker_ref, cargo_class, treaty_ref, settlement_date
		FROM qnm.liability_incident WHERE expiry_date = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityIncidentByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []LiabilityIncident
	for rows.Next() {
		var r LiabilityIncident
		if err := rows.Scan(&r.IncidentNo, &r.LiabilityRef, &r.BrokerRef, &r.CargoClass, &r.TreatyRef, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

