// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerreconciliation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads broker reconciliation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerReconciliationByReconciliationNo returns every broker reconciliation matching the reconciliation no.
func (s *Store) FindBrokerReconciliationByReconciliationNo(ctx context.Context, reconciliationNo string) ([]BrokerReconciliation, error) {
	const q = `SELECT reconciliation_no, broker_ref, lien_flag, cancelled_flag, surveyor_ref, port_of_discharge
		FROM qnm.broker_reconciliation WHERE reconciliation_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reconciliationNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerReconciliationByReconciliationNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerReconciliation
	for rows.Next() {
		var r BrokerReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.BrokerRef, &r.LienFlag, &r.CancelledFlag, &r.SurveyorRef, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerReconciliationByPortOfDischarge returns every broker reconciliation matching the port of discharge.
func (s *Store) FindBrokerReconciliationByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]BrokerReconciliation, error) {
	const q = `SELECT reconciliation_no, broker_ref, lien_flag, cancelled_flag, surveyor_ref, port_of_discharge
		FROM qnm.broker_reconciliation WHERE port_of_discharge = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerReconciliationByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []BrokerReconciliation
	for rows.Next() {
		var r BrokerReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.BrokerRef, &r.LienFlag, &r.CancelledFlag, &r.SurveyorRef, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerReconciliationWithinAppetite4 posts broker reconciliation after the broker amends the slip.
func IsBrokerReconciliationWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsBrokerReconciliationWithinTolerance4 enriches broker reconciliation after the broker amends the slip.
func IsBrokerReconciliationWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsBrokerReconciliationWithinLimit3 reports on broker reconciliation for the claims handler queue.
func IsBrokerReconciliationWithinLimit3(amount float64, ceiling float64) bool {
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

// FindBrokerReconciliationByUpdatedTs returns every broker reconciliation matching the updated ts.
func (s *Store) FindBrokerReconciliationByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]BrokerReconciliation, error) {
	const q = `SELECT reconciliation_no, broker_ref, lien_flag, cancelled_flag, surveyor_ref, port_of_discharge
		FROM qnm.broker_reconciliation WHERE updated_ts = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerReconciliationByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []BrokerReconciliation
	for rows.Next() {
		var r BrokerReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.BrokerRef, &r.LienFlag, &r.CancelledFlag, &r.SurveyorRef, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

