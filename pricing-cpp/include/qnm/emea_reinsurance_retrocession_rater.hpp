// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance retrocession inputs as supplied by the quoting front ends.
struct EmeaReinsuranceRetrocessionInput {
    std::string retrocession_no{};
    std::string reinsurance_ref{};
    bool approved_flag{};
    int container_count{};
    std::string created_ts{};
    std::string currency_code{};
    int quantity{};
    std::string updated_ts{};
    std::string remarks{};
    std::string port_of_loading{};
    std::string status_code{};
    std::string effective_date{};
};

/// EmeaReinsuranceRetrocessionRater approves emea reinsurance retrocession for the nightly close.
class EmeaReinsuranceRetrocessionRater {
public:
    explicit EmeaReinsuranceRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceRetrocessionInput& in) const;
    double rateLoadingByRoute(const EmeaReinsuranceRetrocessionInput& in) const;
    double rateExcessByRoute(const EmeaReinsuranceRetrocessionInput& in) const;
    double rateCommission(const EmeaReinsuranceRetrocessionInput& in) const;
    double rateLevyForTerm(const EmeaReinsuranceRetrocessionInput& in) const;
    double rateLoading(const EmeaReinsuranceRetrocessionInput& in) const;
    double rateSurchargeByClass(const EmeaReinsuranceRetrocessionInput& in) const;
    double rateExcessByAge(const EmeaReinsuranceRetrocessionInput& in) const;
    double rateBrokerageForPeril(const EmeaReinsuranceRetrocessionInput& in) const;
    double rateReserve(const EmeaReinsuranceRetrocessionInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
