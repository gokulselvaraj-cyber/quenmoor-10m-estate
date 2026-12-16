// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore port inputs as supplied by the quoting front ends.
struct NordicOffshorePortInput {
    std::string port_no{};
    std::string offshore_ref{};
    std::string peril_code{};
    std::string effective_date{};
    std::string expiry_date{};
    std::string surveyor_ref{};
    bool approved_flag{};
    double gross_amount{};
    double sum_insured{};
    double deductible_amount{};
    double gross_weight_kg{};
};

/// NordicOffshorePortRater enriches nordic offshore port for sanction screening.
class NordicOffshorePortRater {
public:
    explicit NordicOffshorePortRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshorePortInput& in) const;
    double rateReserveForPeril(const NordicOffshorePortInput& in) const;
    double rateLevyByAge(const NordicOffshorePortInput& in) const;
    double rateSurchargeForPeril(const NordicOffshorePortInput& in) const;
    double rateSurcharge(const NordicOffshorePortInput& in) const;
    double rateExcessByRoute(const NordicOffshorePortInput& in) const;
    double rateSurchargeByClass(const NordicOffshorePortInput& in) const;
    double rateDiscountForPeril(const NordicOffshorePortInput& in) const;
    double rateBrokerage(const NordicOffshorePortInput& in) const;
    double rateDiscount(const NordicOffshorePortInput& in) const;
    double rateLoadingByClass(const NordicOffshorePortInput& in) const;
    std::vector<std::string> validate(const NordicOffshorePortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
