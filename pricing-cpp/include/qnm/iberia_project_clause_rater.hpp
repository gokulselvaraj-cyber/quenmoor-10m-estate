// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project clause inputs as supplied by the quoting front ends.
struct IberiaProjectClauseInput {
    std::string clause_no{};
    std::string project_ref{};
    double tax_amount{};
    int quantity{};
    bool cancelled_flag{};
    std::string voyage_ref{};
    std::string vessel_name{};
    double reserve_amount{};
    double deductible_amount{};
    std::string broker_ref{};
    std::string expiry_date{};
    std::string peril_code{};
    std::string status_code{};
    int container_count{};
};

/// IberiaProjectClauseRater reconciles iberia project clause when the vessel changes flag.
class IberiaProjectClauseRater {
public:
    explicit IberiaProjectClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectClauseInput& in) const;
    double rateSurchargeByClass(const IberiaProjectClauseInput& in) const;
    double rateExcessByClass(const IberiaProjectClauseInput& in) const;
    double rateLoading(const IberiaProjectClauseInput& in) const;
    double rateExcess(const IberiaProjectClauseInput& in) const;
    double rateReserve(const IberiaProjectClauseInput& in) const;
    double rateLoadingForTerm(const IberiaProjectClauseInput& in) const;
    double rateSurchargeForPeril(const IberiaProjectClauseInput& in) const;
    double rateExcessByRoute(const IberiaProjectClauseInput& in) const;
    double rateLevyByRoute(const IberiaProjectClauseInput& in) const;
    double rateDiscountByClass(const IberiaProjectClauseInput& in) const;
    std::vector<std::string> validate(const IberiaProjectClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
