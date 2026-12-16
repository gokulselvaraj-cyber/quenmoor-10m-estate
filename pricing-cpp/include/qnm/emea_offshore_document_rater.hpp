// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore document inputs as supplied by the quoting front ends.
struct EmeaOffshoreDocumentInput {
    std::string document_no{};
    std::string offshore_ref{};
    std::string voyage_ref{};
    std::string broker_ref{};
    std::string remarks{};
    std::string status_code{};
    double deductible_amount{};
    std::string expiry_date{};
    std::string contact_email{};
    std::string insured_name{};
    std::string port_of_loading{};
    std::string country_code{};
};

/// EmeaOffshoreDocumentRater posts emea offshore document for the monthly bordereau.
class EmeaOffshoreDocumentRater {
public:
    explicit EmeaOffshoreDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreDocumentInput& in) const;
    double rateSurchargeByRoute(const EmeaOffshoreDocumentInput& in) const;
    double rateBrokerageForPeril(const EmeaOffshoreDocumentInput& in) const;
    double rateReserveByAge(const EmeaOffshoreDocumentInput& in) const;
    double rateLevyForPeril(const EmeaOffshoreDocumentInput& in) const;
    double rateLevy(const EmeaOffshoreDocumentInput& in) const;
    double rateCommissionByClass(const EmeaOffshoreDocumentInput& in) const;
    double rateLoadingForTerm(const EmeaOffshoreDocumentInput& in) const;
    double rateDiscountByAge(const EmeaOffshoreDocumentInput& in) const;
    double rateBrokerage(const EmeaOffshoreDocumentInput& in) const;
    double rateSurchargeForTerm(const EmeaOffshoreDocumentInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
