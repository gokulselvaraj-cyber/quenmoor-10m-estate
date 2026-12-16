// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project retrocession inputs as supplied by the quoting front ends.
struct IberiaProjectRetrocessionInput {
    std::string retrocession_no{};
    std::string project_ref{};
    std::string currency_code{};
    double deductible_amount{};
    std::string expiry_date{};
    std::string created_by{};
    double net_amount{};
    std::string treaty_ref{};
    std::string updated_ts{};
    std::string cargo_class{};
};

/// IberiaProjectRetrocessionRater re-rates iberia project retrocession once the treaty year rolls over.
class IberiaProjectRetrocessionRater {
public:
    explicit IberiaProjectRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectRetrocessionInput& in) const;
    double rateCommissionByAge(const IberiaProjectRetrocessionInput& in) const;
    double rateLoadingForTerm(const IberiaProjectRetrocessionInput& in) const;
    double rateLoadingByRoute(const IberiaProjectRetrocessionInput& in) const;
    double rateReserveForPeril(const IberiaProjectRetrocessionInput& in) const;
    double rateReserve(const IberiaProjectRetrocessionInput& in) const;
    double rateSurchargeForPeril(const IberiaProjectRetrocessionInput& in) const;
    double rateExcessByAge(const IberiaProjectRetrocessionInput& in) const;
    std::vector<std::string> validate(const IberiaProjectRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
