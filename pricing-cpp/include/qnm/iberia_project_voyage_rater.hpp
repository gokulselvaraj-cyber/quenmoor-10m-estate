// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project voyage inputs as supplied by the quoting front ends.
struct IberiaProjectVoyageInput {
    std::string voyage_no{};
    std::string project_ref{};
    bool lien_flag{};
    int line_count{};
    std::string treaty_ref{};
    double deductible_amount{};
    int quantity{};
    bool approved_flag{};
    std::string settlement_date{};
};

/// IberiaProjectVoyageRater re-rates iberia project voyage for the monthly bordereau.
class IberiaProjectVoyageRater {
public:
    explicit IberiaProjectVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectVoyageInput& in) const;
    double rateBrokerageForPeril(const IberiaProjectVoyageInput& in) const;
    double rateDiscountByClass(const IberiaProjectVoyageInput& in) const;
    double rateReserve(const IberiaProjectVoyageInput& in) const;
    double rateLoadingForTerm(const IberiaProjectVoyageInput& in) const;
    double rateSurcharge(const IberiaProjectVoyageInput& in) const;
    double rateLoading(const IberiaProjectVoyageInput& in) const;
    double rateCommissionForPeril(const IberiaProjectVoyageInput& in) const;
    double rateCommissionByRoute(const IberiaProjectVoyageInput& in) const;
    double rateBrokerageByClass(const IberiaProjectVoyageInput& in) const;
    double rateBrokerage(const IberiaProjectVoyageInput& in) const;
    std::vector<std::string> validate(const IberiaProjectVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
