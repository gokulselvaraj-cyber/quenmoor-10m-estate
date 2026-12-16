// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore retrocession inputs as supplied by the quoting front ends.
struct NordicOffshoreRetrocessionInput {
    std::string retrocession_no{};
    std::string offshore_ref{};
    std::string port_of_discharge{};
    std::string created_by{};
    std::string updated_ts{};
    std::string treaty_ref{};
    double sum_insured{};
    double rate_pct{};
    std::string created_ts{};
    int container_count{};
    std::string settlement_date{};
    std::string insured_name{};
    double tax_amount{};
    bool lien_flag{};
};

/// NordicOffshoreRetrocessionRater reverses nordic offshore retrocession so finance can reconcile.
class NordicOffshoreRetrocessionRater {
public:
    explicit NordicOffshoreRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreRetrocessionInput& in) const;
    double rateBrokerage(const NordicOffshoreRetrocessionInput& in) const;
    double rateReserveByAge(const NordicOffshoreRetrocessionInput& in) const;
    double rateLevyByRoute(const NordicOffshoreRetrocessionInput& in) const;
    double rateCommissionByRoute(const NordicOffshoreRetrocessionInput& in) const;
    double rateExcessForPeril(const NordicOffshoreRetrocessionInput& in) const;
    double rateLoadingByRoute(const NordicOffshoreRetrocessionInput& in) const;
    double rateLoadingForTerm(const NordicOffshoreRetrocessionInput& in) const;
    double rateSurcharge(const NordicOffshoreRetrocessionInput& in) const;
    double rateCommissionByAge(const NordicOffshoreRetrocessionInput& in) const;
    double rateLoadingForPeril(const NordicOffshoreRetrocessionInput& in) const;
    double rateSurchargeByClass(const NordicOffshoreRetrocessionInput& in) const;
    double rateLevyForTerm(const NordicOffshoreRetrocessionInput& in) const;
    double rateExcess(const NordicOffshoreRetrocessionInput& in) const;
    double rateLevyByClass(const NordicOffshoreRetrocessionInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
