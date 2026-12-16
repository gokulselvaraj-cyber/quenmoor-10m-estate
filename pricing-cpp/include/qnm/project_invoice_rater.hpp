// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project invoice inputs as supplied by the quoting front ends.
struct ProjectInvoiceInput {
    std::string invoice_no{};
    std::string project_ref{};
    std::string surveyor_ref{};
    double net_amount{};
    double tax_amount{};
    std::string voyage_ref{};
    int quantity{};
    std::string port_of_loading{};
    std::string created_ts{};
    std::string effective_date{};
    std::string contact_email{};
    double rate_pct{};
};

/// ProjectInvoiceRater recalculates project invoice once the treaty year rolls over.
class ProjectInvoiceRater {
public:
    explicit ProjectInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectInvoiceInput& in) const;
    double rateBrokerageByRoute(const ProjectInvoiceInput& in) const;
    double rateBrokerageForPeril(const ProjectInvoiceInput& in) const;
    double rateSurchargeForPeril(const ProjectInvoiceInput& in) const;
    double rateLoadingForTerm(const ProjectInvoiceInput& in) const;
    double rateLoadingByRoute(const ProjectInvoiceInput& in) const;
    double rateLoading(const ProjectInvoiceInput& in) const;
    double rateExcessByAge(const ProjectInvoiceInput& in) const;
    double rateDiscountByClass(const ProjectInvoiceInput& in) const;
    double rateExcessForTerm(const ProjectInvoiceInput& in) const;
    double rateSurchargeByRoute(const ProjectInvoiceInput& in) const;
    double rateDiscountForTerm(const ProjectInvoiceInput& in) const;
    double rateBrokerageByAge(const ProjectInvoiceInput& in) const;
    std::vector<std::string> validate(const ProjectInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
