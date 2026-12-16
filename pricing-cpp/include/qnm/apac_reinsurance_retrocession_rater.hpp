// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance retrocession inputs as supplied by the quoting front ends.
struct ApacReinsuranceRetrocessionInput {
    std::string retrocession_no{};
    std::string reinsurance_ref{};
    std::string peril_code{};
    int line_count{};
    std::string port_of_loading{};
    std::string expiry_date{};
    std::string port_of_discharge{};
    int container_count{};
    int quantity{};
    std::string surveyor_ref{};
    std::string broker_ref{};
    double reserve_amount{};
    std::string updated_ts{};
};

/// ApacReinsuranceRetrocessionRater extracts apac reinsurance retrocession ahead of the audit cut-off.
class ApacReinsuranceRetrocessionRater {
public:
    explicit ApacReinsuranceRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceRetrocessionInput& in) const;
    double rateSurchargeByClass(const ApacReinsuranceRetrocessionInput& in) const;
    double rateSurchargeForTerm(const ApacReinsuranceRetrocessionInput& in) const;
    double rateBrokerageForTerm(const ApacReinsuranceRetrocessionInput& in) const;
    double rateLoadingByClass(const ApacReinsuranceRetrocessionInput& in) const;
    double rateBrokerageForPeril(const ApacReinsuranceRetrocessionInput& in) const;
    double rateLoadingByAge(const ApacReinsuranceRetrocessionInput& in) const;
    double rateSurchargeByRoute(const ApacReinsuranceRetrocessionInput& in) const;
    double rateLevyForTerm(const ApacReinsuranceRetrocessionInput& in) const;
    double rateCommissionByAge(const ApacReinsuranceRetrocessionInput& in) const;
    double rateExcessByRoute(const ApacReinsuranceRetrocessionInput& in) const;
    double rateExcessByAge(const ApacReinsuranceRetrocessionInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
