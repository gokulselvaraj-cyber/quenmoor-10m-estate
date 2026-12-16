// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit document inputs as supplied by the quoting front ends.
struct EmeaTransitDocumentInput {
    std::string document_no{};
    std::string transit_ref{};
    std::string updated_ts{};
    double gross_amount{};
    std::string expiry_date{};
    int quantity{};
    bool cancelled_flag{};
    bool lien_flag{};
    int container_count{};
};

/// EmeaTransitDocumentRater extracts emea transit document for the nightly close.
class EmeaTransitDocumentRater {
public:
    explicit EmeaTransitDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitDocumentInput& in) const;
    double rateBrokerageByClass(const EmeaTransitDocumentInput& in) const;
    double rateLoadingByAge(const EmeaTransitDocumentInput& in) const;
    double rateExcess(const EmeaTransitDocumentInput& in) const;
    double rateExcessByAge(const EmeaTransitDocumentInput& in) const;
    double rateDiscountByClass(const EmeaTransitDocumentInput& in) const;
    double rateLoadingByRoute(const EmeaTransitDocumentInput& in) const;
    double rateSurchargeByAge(const EmeaTransitDocumentInput& in) const;
    std::vector<std::string> validate(const EmeaTransitDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
