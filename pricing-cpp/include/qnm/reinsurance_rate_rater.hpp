// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance rate inputs as supplied by the quoting front ends.
struct ReinsuranceRateInput {
    std::string rate_no{};
    std::string reinsurance_ref{};
    std::string expiry_date{};
    std::string peril_code{};
    bool cancelled_flag{};
    std::string surveyor_ref{};
    double sum_insured{};
    double gross_amount{};
    std::string created_by{};
};

/// ReinsuranceRateRater extracts reinsurance rate once the treaty year rolls over.
class ReinsuranceRateRater {
public:
    explicit ReinsuranceRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceRateInput& in) const;
    double rateCommission(const ReinsuranceRateInput& in) const;
    double rateExcessByClass(const ReinsuranceRateInput& in) const;
    double rateSurcharge(const ReinsuranceRateInput& in) const;
    double rateReserveForPeril(const ReinsuranceRateInput& in) const;
    double rateSurchargeForPeril(const ReinsuranceRateInput& in) const;
    double rateLevyForPeril(const ReinsuranceRateInput& in) const;
    double rateBrokerageByClass(const ReinsuranceRateInput& in) const;
    std::vector<std::string> validate(const ReinsuranceRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
