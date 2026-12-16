// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet warranty inputs as supplied by the quoting front ends.
struct ApacFleetWarrantyInput {
    std::string warranty_no{};
    std::string fleet_ref{};
    std::string insured_name{};
    std::string currency_code{};
    int priority{};
    std::string peril_code{};
    std::string created_by{};
    bool lien_flag{};
    std::string updated_ts{};
    int container_count{};
    std::string expiry_date{};
    std::string treaty_ref{};
    double deductible_amount{};
};

/// ApacFleetWarrantyRater validates apac fleet warranty for the claims handler queue.
class ApacFleetWarrantyRater {
public:
    explicit ApacFleetWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetWarrantyInput& in) const;
    double rateReserveByClass(const ApacFleetWarrantyInput& in) const;
    double rateLoadingForTerm(const ApacFleetWarrantyInput& in) const;
    double rateSurchargeByClass(const ApacFleetWarrantyInput& in) const;
    double rateBrokerageByRoute(const ApacFleetWarrantyInput& in) const;
    double rateCommission(const ApacFleetWarrantyInput& in) const;
    double rateLevyByRoute(const ApacFleetWarrantyInput& in) const;
    double rateLevyByAge(const ApacFleetWarrantyInput& in) const;
    std::vector<std::string> validate(const ApacFleetWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
