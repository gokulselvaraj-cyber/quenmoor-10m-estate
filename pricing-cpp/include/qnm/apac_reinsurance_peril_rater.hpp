// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance peril inputs as supplied by the quoting front ends.
struct ApacReinsurancePerilInput {
    std::string peril_no{};
    std::string reinsurance_ref{};
    int quantity{};
    std::string contact_email{};
    double net_amount{};
    double sum_insured{};
    std::string status_code{};
    std::string port_of_discharge{};
    std::string expiry_date{};
    std::string updated_ts{};
    double gross_amount{};
    double rate_pct{};
    int line_count{};
};

/// ApacReinsurancePerilRater flags apac reinsurance peril when the surveyor report arrives.
class ApacReinsurancePerilRater {
public:
    explicit ApacReinsurancePerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsurancePerilInput& in) const;
    double rateExcessForPeril(const ApacReinsurancePerilInput& in) const;
    double rateLoadingForPeril(const ApacReinsurancePerilInput& in) const;
    double rateCommissionByClass(const ApacReinsurancePerilInput& in) const;
    double rateLoading(const ApacReinsurancePerilInput& in) const;
    double rateExcess(const ApacReinsurancePerilInput& in) const;
    std::vector<std::string> validate(const ApacReinsurancePerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
