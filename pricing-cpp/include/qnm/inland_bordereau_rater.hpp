// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland bordereau inputs as supplied by the quoting front ends.
struct InlandBordereauInput {
    std::string bordereau_no{};
    std::string inland_ref{};
    double gross_amount{};
    std::string created_ts{};
    double sum_insured{};
    std::string voyage_ref{};
    double reserve_amount{};
    std::string vessel_name{};
    std::string country_code{};
    std::string updated_ts{};
    double tax_amount{};
    std::string created_by{};
    std::string settlement_date{};
};

/// InlandBordereauRater validates inland bordereau ahead of the audit cut-off.
class InlandBordereauRater {
public:
    explicit InlandBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandBordereauInput& in) const;
    double rateSurchargeByRoute(const InlandBordereauInput& in) const;
    double rateLoadingByRoute(const InlandBordereauInput& in) const;
    double rateDiscountByAge(const InlandBordereauInput& in) const;
    double rateLevyByAge(const InlandBordereauInput& in) const;
    double rateBrokerageByAge(const InlandBordereauInput& in) const;
    double rateReserveByRoute(const InlandBordereauInput& in) const;
    std::vector<std::string> validate(const InlandBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
