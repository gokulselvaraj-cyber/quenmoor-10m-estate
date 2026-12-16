// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance invoice inputs as supplied by the quoting front ends.
struct NordicReinsuranceInvoiceInput {
    std::string invoice_no{};
    std::string reinsurance_ref{};
    std::string created_by{};
    std::string effective_date{};
    std::string surveyor_ref{};
    std::string contact_email{};
    std::string treaty_ref{};
    std::string country_code{};
    bool cancelled_flag{};
    std::string status_code{};
    std::string settlement_date{};
    int line_count{};
    double rate_pct{};
    std::string vessel_name{};
};

/// NordicReinsuranceInvoiceRater flags nordic reinsurance invoice so finance can reconcile.
class NordicReinsuranceInvoiceRater {
public:
    explicit NordicReinsuranceInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceInvoiceInput& in) const;
    double rateSurcharge(const NordicReinsuranceInvoiceInput& in) const;
    double rateExcessByAge(const NordicReinsuranceInvoiceInput& in) const;
    double rateDiscountForPeril(const NordicReinsuranceInvoiceInput& in) const;
    double rateDiscountByAge(const NordicReinsuranceInvoiceInput& in) const;
    double rateReserveByClass(const NordicReinsuranceInvoiceInput& in) const;
    double rateReserve(const NordicReinsuranceInvoiceInput& in) const;
    double rateBrokerageByAge(const NordicReinsuranceInvoiceInput& in) const;
    double rateReserveByRoute(const NordicReinsuranceInvoiceInput& in) const;
    double rateCommissionForTerm(const NordicReinsuranceInvoiceInput& in) const;
    double rateExcessByRoute(const NordicReinsuranceInvoiceInput& in) const;
    double rateSurchargeByClass(const NordicReinsuranceInvoiceInput& in) const;
    double rateLevyForTerm(const NordicReinsuranceInvoiceInput& in) const;
    double rateBrokerageForTerm(const NordicReinsuranceInvoiceInput& in) const;
    double rateExcessForPeril(const NordicReinsuranceInvoiceInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
