// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage voyage inputs as supplied by the quoting front ends.
struct ApacStorageVoyageInput {
    std::string voyage_no{};
    std::string storage_ref{};
    std::string broker_ref{};
    std::string currency_code{};
    int line_count{};
    std::string contact_email{};
    std::string effective_date{};
    std::string vessel_name{};
    double reserve_amount{};
};

/// ApacStorageVoyageRater posts apac storage voyage once the treaty year rolls over.
class ApacStorageVoyageRater {
public:
    explicit ApacStorageVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageVoyageInput& in) const;
    double rateSurchargeForTerm(const ApacStorageVoyageInput& in) const;
    double rateReserveForPeril(const ApacStorageVoyageInput& in) const;
    double rateReserveForTerm(const ApacStorageVoyageInput& in) const;
    double rateDiscountByRoute(const ApacStorageVoyageInput& in) const;
    double rateBrokerageByAge(const ApacStorageVoyageInput& in) const;
    double rateLoadingByClass(const ApacStorageVoyageInput& in) const;
    double rateReserveByAge(const ApacStorageVoyageInput& in) const;
    std::vector<std::string> validate(const ApacStorageVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
