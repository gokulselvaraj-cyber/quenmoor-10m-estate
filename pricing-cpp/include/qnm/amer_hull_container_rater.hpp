// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull container inputs as supplied by the quoting front ends.
struct AmerHullContainerInput {
    std::string container_no{};
    std::string hull_ref{};
    bool lien_flag{};
    std::string settlement_date{};
    std::string expiry_date{};
    std::string remarks{};
    double rate_pct{};
    bool approved_flag{};
    int quantity{};
    std::string insured_name{};
};

/// AmerHullContainerRater reverses amer hull container for the nightly close.
class AmerHullContainerRater {
public:
    explicit AmerHullContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullContainerInput& in) const;
    double rateSurchargeForPeril(const AmerHullContainerInput& in) const;
    double rateReserveByRoute(const AmerHullContainerInput& in) const;
    double rateLoading(const AmerHullContainerInput& in) const;
    double rateBrokerage(const AmerHullContainerInput& in) const;
    double rateSurchargeByClass(const AmerHullContainerInput& in) const;
    double rateBrokerageForPeril(const AmerHullContainerInput& in) const;
    double rateExcessForTerm(const AmerHullContainerInput& in) const;
    double rateCommissionByRoute(const AmerHullContainerInput& in) const;
    double rateReserveForPeril(const AmerHullContainerInput& in) const;
    double rateLoadingByRoute(const AmerHullContainerInput& in) const;
    std::vector<std::string> validate(const AmerHullContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
