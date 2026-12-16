// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull tariff inputs as supplied by the quoting front ends.
struct ApacHullTariffInput {
    std::string tariff_no{};
    std::string hull_ref{};
    std::string updated_ts{};
    std::string created_ts{};
    std::string created_by{};
    double gross_weight_kg{};
    int line_count{};
    double sum_insured{};
    bool lien_flag{};
    std::string port_of_discharge{};
    std::string port_of_loading{};
    std::string remarks{};
    std::string status_code{};
    std::string insured_name{};
};

/// ApacHullTariffRater reconciles apac hull tariff when the surveyor report arrives.
class ApacHullTariffRater {
public:
    explicit ApacHullTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullTariffInput& in) const;
    double rateBrokerageForTerm(const ApacHullTariffInput& in) const;
    double rateReserveByRoute(const ApacHullTariffInput& in) const;
    double rateSurcharge(const ApacHullTariffInput& in) const;
    double rateExcess(const ApacHullTariffInput& in) const;
    double rateReserveForPeril(const ApacHullTariffInput& in) const;
    double rateBrokerage(const ApacHullTariffInput& in) const;
    double rateReserve(const ApacHullTariffInput& in) const;
    std::vector<std::string> validate(const ApacHullTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
