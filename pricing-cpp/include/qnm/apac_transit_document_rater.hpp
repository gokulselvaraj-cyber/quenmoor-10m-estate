// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit document inputs as supplied by the quoting front ends.
struct ApacTransitDocumentInput {
    std::string document_no{};
    std::string transit_ref{};
    std::string expiry_date{};
    bool lien_flag{};
    double sum_insured{};
    std::string created_by{};
    std::string updated_ts{};
    std::string contact_email{};
    std::string remarks{};
};

/// ApacTransitDocumentRater flags apac transit document when the vessel changes flag.
class ApacTransitDocumentRater {
public:
    explicit ApacTransitDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitDocumentInput& in) const;
    double rateLevyByClass(const ApacTransitDocumentInput& in) const;
    double rateLevyByAge(const ApacTransitDocumentInput& in) const;
    double rateSurchargeForPeril(const ApacTransitDocumentInput& in) const;
    double rateDiscount(const ApacTransitDocumentInput& in) const;
    double rateReserveByRoute(const ApacTransitDocumentInput& in) const;
    double rateReserve(const ApacTransitDocumentInput& in) const;
    double rateBrokerageByAge(const ApacTransitDocumentInput& in) const;
    double rateDiscountForPeril(const ApacTransitDocumentInput& in) const;
    double rateDiscountByRoute(const ApacTransitDocumentInput& in) const;
    std::vector<std::string> validate(const ApacTransitDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
