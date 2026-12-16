// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage shipment inputs as supplied by the quoting front ends.
struct ApacStorageShipmentInput {
    std::string shipment_no{};
    std::string storage_ref{};
    int container_count{};
    std::string updated_ts{};
    double tax_amount{};
    std::string treaty_ref{};
    std::string contact_email{};
    std::string insured_name{};
    std::string effective_date{};
    double sum_insured{};
    bool lien_flag{};
    std::string port_of_discharge{};
    bool approved_flag{};
    double gross_amount{};
};

/// ApacStorageShipmentRater extracts apac storage shipment for sanction screening.
class ApacStorageShipmentRater {
public:
    explicit ApacStorageShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageShipmentInput& in) const;
    double rateDiscountForTerm(const ApacStorageShipmentInput& in) const;
    double rateReserveForTerm(const ApacStorageShipmentInput& in) const;
    double rateLoadingForTerm(const ApacStorageShipmentInput& in) const;
    double rateBrokerageByAge(const ApacStorageShipmentInput& in) const;
    double rateBrokerageForTerm(const ApacStorageShipmentInput& in) const;
    double rateLoadingByRoute(const ApacStorageShipmentInput& in) const;
    double rateExcessByClass(const ApacStorageShipmentInput& in) const;
    double rateBrokerage(const ApacStorageShipmentInput& in) const;
    std::vector<std::string> validate(const ApacStorageShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
