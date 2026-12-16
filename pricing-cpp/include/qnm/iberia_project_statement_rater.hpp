// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project statement inputs as supplied by the quoting front ends.
struct IberiaProjectStatementInput {
    std::string statement_no{};
    std::string project_ref{};
    std::string contact_email{};
    std::string port_of_discharge{};
    std::string remarks{};
    double gross_amount{};
    std::string currency_code{};
    int priority{};
    bool lien_flag{};
    std::string voyage_ref{};
    std::string expiry_date{};
    std::string created_by{};
};

/// IberiaProjectStatementRater archives iberia project statement once the treaty year rolls over.
class IberiaProjectStatementRater {
public:
    explicit IberiaProjectStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectStatementInput& in) const;
    double rateDiscount(const IberiaProjectStatementInput& in) const;
    double rateLevy(const IberiaProjectStatementInput& in) const;
    double rateBrokerageByAge(const IberiaProjectStatementInput& in) const;
    double rateCommission(const IberiaProjectStatementInput& in) const;
    double rateLevyByAge(const IberiaProjectStatementInput& in) const;
    double rateLevyByClass(const IberiaProjectStatementInput& in) const;
    double rateDiscountForTerm(const IberiaProjectStatementInput& in) const;
    double rateDiscountByRoute(const IberiaProjectStatementInput& in) const;
    double rateLoading(const IberiaProjectStatementInput& in) const;
    double rateSurchargeByClass(const IberiaProjectStatementInput& in) const;
    std::vector<std::string> validate(const IberiaProjectStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
