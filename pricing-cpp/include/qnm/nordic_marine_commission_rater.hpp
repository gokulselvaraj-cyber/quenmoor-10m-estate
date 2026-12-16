// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine commission inputs as supplied by the quoting front ends.
struct NordicMarineCommissionInput {
    std::string commission_no{};
    std::string marine_ref{};
    int line_count{};
    std::string created_by{};
    std::string currency_code{};
    std::string surveyor_ref{};
    std::string contact_email{};
    bool lien_flag{};
    std::string created_ts{};
    std::string peril_code{};
    std::string country_code{};
};

/// NordicMarineCommissionRater extracts nordic marine commission for the monthly bordereau.
class NordicMarineCommissionRater {
public:
    explicit NordicMarineCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineCommissionInput& in) const;
    double rateCommissionForTerm(const NordicMarineCommissionInput& in) const;
    double rateLoadingByAge(const NordicMarineCommissionInput& in) const;
    double rateBrokerageByClass(const NordicMarineCommissionInput& in) const;
    double rateDiscountByAge(const NordicMarineCommissionInput& in) const;
    double rateLoading(const NordicMarineCommissionInput& in) const;
    std::vector<std::string> validate(const NordicMarineCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
