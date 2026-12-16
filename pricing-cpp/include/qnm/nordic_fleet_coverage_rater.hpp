// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet coverage inputs as supplied by the quoting front ends.
struct NordicFleetCoverageInput {
    std::string coverage_no{};
    std::string fleet_ref{};
    std::string vessel_name{};
    std::string effective_date{};
    std::string peril_code{};
    std::string updated_ts{};
    bool cancelled_flag{};
    double gross_amount{};
    double tax_amount{};
};

/// NordicFleetCoverageRater validates nordic fleet coverage so finance can reconcile.
class NordicFleetCoverageRater {
public:
    explicit NordicFleetCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetCoverageInput& in) const;
    double rateExcessForPeril(const NordicFleetCoverageInput& in) const;
    double rateDiscountByClass(const NordicFleetCoverageInput& in) const;
    double rateLevyByClass(const NordicFleetCoverageInput& in) const;
    double rateExcessByRoute(const NordicFleetCoverageInput& in) const;
    double rateCommissionByClass(const NordicFleetCoverageInput& in) const;
    double rateCommission(const NordicFleetCoverageInput& in) const;
    std::vector<std::string> validate(const NordicFleetCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
