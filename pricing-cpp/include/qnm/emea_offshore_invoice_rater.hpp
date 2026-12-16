// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore invoice inputs as supplied by the quoting front ends.
struct EmeaOffshoreInvoiceInput {
    std::string invoice_no{};
    std::string offshore_ref{};
    std::string settlement_date{};
    std::string voyage_ref{};
    std::string effective_date{};
    std::string expiry_date{};
    std::string vessel_name{};
    bool lien_flag{};
    int line_count{};
    int priority{};
};

/// EmeaOffshoreInvoiceRater recalculates emea offshore invoice when the vessel changes flag.
class EmeaOffshoreInvoiceRater {
public:
    explicit EmeaOffshoreInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreInvoiceInput& in) const;
    double rateSurchargeByRoute(const EmeaOffshoreInvoiceInput& in) const;
    double rateReserveByRoute(const EmeaOffshoreInvoiceInput& in) const;
    double rateExcessByRoute(const EmeaOffshoreInvoiceInput& in) const;
    double rateBrokerageByAge(const EmeaOffshoreInvoiceInput& in) const;
    double rateReserveForPeril(const EmeaOffshoreInvoiceInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
