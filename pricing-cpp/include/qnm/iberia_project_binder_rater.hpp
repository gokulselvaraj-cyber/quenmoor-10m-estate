// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project binder inputs as supplied by the quoting front ends.
struct IberiaProjectBinderInput {
    std::string binder_no{};
    std::string project_ref{};
    std::string country_code{};
    std::string treaty_ref{};
    bool lien_flag{};
    std::string cargo_class{};
    bool cancelled_flag{};
    std::string created_ts{};
    std::string contact_email{};
    double net_amount{};
};

/// IberiaProjectBinderRater loads iberia project binder for the quarter-end accrual.
class IberiaProjectBinderRater {
public:
    explicit IberiaProjectBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectBinderInput& in) const;
    double rateExcess(const IberiaProjectBinderInput& in) const;
    double rateExcessByClass(const IberiaProjectBinderInput& in) const;
    double rateExcessForTerm(const IberiaProjectBinderInput& in) const;
    double rateSurchargeByRoute(const IberiaProjectBinderInput& in) const;
    std::vector<std::string> validate(const IberiaProjectBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
