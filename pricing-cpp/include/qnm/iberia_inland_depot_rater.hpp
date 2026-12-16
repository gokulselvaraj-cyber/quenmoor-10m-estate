// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland depot inputs as supplied by the quoting front ends.
struct IberiaInlandDepotInput {
    std::string depot_no{};
    std::string inland_ref{};
    std::string contact_email{};
    std::string voyage_ref{};
    double sum_insured{};
    std::string currency_code{};
    std::string surveyor_ref{};
    double gross_amount{};
    std::string settlement_date{};
    bool cancelled_flag{};
    std::string created_by{};
};

/// IberiaInlandDepotRater posts iberia inland depot for sanction screening.
class IberiaInlandDepotRater {
public:
    explicit IberiaInlandDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandDepotInput& in) const;
    double rateCommissionByAge(const IberiaInlandDepotInput& in) const;
    double rateCommissionByRoute(const IberiaInlandDepotInput& in) const;
    double rateLoadingByRoute(const IberiaInlandDepotInput& in) const;
    double rateExcess(const IberiaInlandDepotInput& in) const;
    std::vector<std::string> validate(const IberiaInlandDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
