// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability invoice inputs as supplied by the quoting front ends.
struct EmeaLiabilityInvoiceInput {
    std::string invoice_no{};
    std::string liability_ref{};
    double net_amount{};
    std::string status_code{};
    int quantity{};
    bool lien_flag{};
    bool approved_flag{};
    int line_count{};
    std::string expiry_date{};
    std::string created_by{};
    std::string port_of_loading{};
    std::string surveyor_ref{};
    std::string remarks{};
    std::string updated_ts{};
};

/// EmeaLiabilityInvoiceRater approves emea liability invoice when the vessel changes flag.
class EmeaLiabilityInvoiceRater {
public:
    explicit EmeaLiabilityInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityInvoiceInput& in) const;
    double rateSurchargeByClass(const EmeaLiabilityInvoiceInput& in) const;
    double rateBrokerageByClass(const EmeaLiabilityInvoiceInput& in) const;
    double rateExcessByAge(const EmeaLiabilityInvoiceInput& in) const;
    double rateLoadingByRoute(const EmeaLiabilityInvoiceInput& in) const;
    double rateCommissionForPeril(const EmeaLiabilityInvoiceInput& in) const;
    double rateExcess(const EmeaLiabilityInvoiceInput& in) const;
    double rateDiscountByClass(const EmeaLiabilityInvoiceInput& in) const;
    double rateCommission(const EmeaLiabilityInvoiceInput& in) const;
    double rateSurchargeByRoute(const EmeaLiabilityInvoiceInput& in) const;
    double rateSurchargeByAge(const EmeaLiabilityInvoiceInput& in) const;
    double rateCommissionByAge(const EmeaLiabilityInvoiceInput& in) const;
    double rateLoadingByAge(const EmeaLiabilityInvoiceInput& in) const;
    double rateReserve(const EmeaLiabilityInvoiceInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
