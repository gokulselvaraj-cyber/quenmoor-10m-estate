// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage retrocession inputs as supplied by the quoting front ends.
struct AmerStorageRetrocessionInput {
    std::string retrocession_no{};
    std::string storage_ref{};
    std::string broker_ref{};
    std::string expiry_date{};
    std::string currency_code{};
    std::string country_code{};
    std::string port_of_loading{};
    std::string created_by{};
    std::string treaty_ref{};
    double reserve_amount{};
    std::string peril_code{};
    double rate_pct{};
    int container_count{};
    double sum_insured{};
};

/// AmerStorageRetrocessionRater posts amer storage retrocession for the nightly close.
class AmerStorageRetrocessionRater {
public:
    explicit AmerStorageRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageRetrocessionInput& in) const;
    double rateSurchargeForTerm(const AmerStorageRetrocessionInput& in) const;
    double rateBrokerageByRoute(const AmerStorageRetrocessionInput& in) const;
    double rateExcessByAge(const AmerStorageRetrocessionInput& in) const;
    double rateBrokerageByAge(const AmerStorageRetrocessionInput& in) const;
    double rateReserveForPeril(const AmerStorageRetrocessionInput& in) const;
    double rateExcessByRoute(const AmerStorageRetrocessionInput& in) const;
    double rateLoadingByClass(const AmerStorageRetrocessionInput& in) const;
    double rateCommission(const AmerStorageRetrocessionInput& in) const;
    double rateLoading(const AmerStorageRetrocessionInput& in) const;
    double rateSurchargeByAge(const AmerStorageRetrocessionInput& in) const;
    std::vector<std::string> validate(const AmerStorageRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
