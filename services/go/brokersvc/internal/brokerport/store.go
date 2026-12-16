// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerport

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads broker port data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerPortByPortNo returns every broker port matching the port no.
func (s *Store) FindBrokerPortByPortNo(ctx context.Context, portNo string) ([]BrokerPort, error) {
	const q = `SELECT port_no, broker_ref, lien_flag, cargo_class, currency_code, reserve_amount
		FROM qnm.broker_port WHERE port_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerPortByPortNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerPort
	for rows.Next() {
		var r BrokerPort
		if err := rows.Scan(&r.PortNo, &r.BrokerRef, &r.LienFlag, &r.CargoClass, &r.CurrencyCode, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerPortByPortNo2 returns every broker port matching the port no.
func (s *Store) FindBrokerPortByPortNo2(ctx context.Context, portNo string) ([]BrokerPort, error) {
	const q = `SELECT port_no, broker_ref, lien_flag, cargo_class, currency_code, reserve_amount
		FROM qnm.broker_port WHERE port_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerPortByPortNo2: %w", err)
	}
	defer rows.Close()
	var out []BrokerPort
	for rows.Next() {
		var r BrokerPort
		if err := rows.Scan(&r.PortNo, &r.BrokerRef, &r.LienFlag, &r.CargoClass, &r.CurrencyCode, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerPortByPortOfDischarge returns every broker port matching the port of discharge.
func (s *Store) FindBrokerPortByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]BrokerPort, error) {
	const q = `SELECT port_no, broker_ref, lien_flag, cargo_class, currency_code, reserve_amount
		FROM qnm.broker_port WHERE port_of_discharge = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerPortByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []BrokerPort
	for rows.Next() {
		var r BrokerPort
		if err := rows.Scan(&r.PortNo, &r.BrokerRef, &r.LienFlag, &r.CargoClass, &r.CurrencyCode, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerPortByPortNo3 returns every broker port matching the port no.
func (s *Store) FindBrokerPortByPortNo3(ctx context.Context, portNo string) ([]BrokerPort, error) {
	const q = `SELECT port_no, broker_ref, lien_flag, cargo_class, currency_code, reserve_amount
		FROM qnm.broker_port WHERE port_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerPortByPortNo3: %w", err)
	}
	defer rows.Close()
	var out []BrokerPort
	for rows.Next() {
		var r BrokerPort
		if err := rows.Scan(&r.PortNo, &r.BrokerRef, &r.LienFlag, &r.CargoClass, &r.CurrencyCode, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

