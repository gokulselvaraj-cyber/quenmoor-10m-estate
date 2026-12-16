// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo document inputs as supplied by the quoting front ends.
struct EmeaCargoDocumentInput {
    std::string document_no{};
    std::string cargo_ref{};
    std::string contact_email{};
    double net_amount{};
    int container_count{};
    double sum_insured{};
    std::string created_by{};
    double rate_pct{};
    std::string created_ts{};
    std::string expiry_date{};
};

/// EmeaCargoDocumentRater archives emea cargo document for the nightly close.
class EmeaCargoDocumentRater {
public:
    explicit EmeaCargoDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoDocumentInput& in) const;
    double rateDiscount(const EmeaCargoDocumentInput& in) const;
    double rateSurcharge(const EmeaCargoDocumentInput& in) const;
    double rateExcessForTerm(const EmeaCargoDocumentInput& in) const;
    double rateLoading(const EmeaCargoDocumentInput& in) const;
    double rateSurchargeByRoute(const EmeaCargoDocumentInput& in) const;
    double rateCommissionByAge(const EmeaCargoDocumentInput& in) const;
    double rateExcessByRoute(const EmeaCargoDocumentInput& in) const;
    double rateLoadingForPeril(const EmeaCargoDocumentInput& in) const;
    double rateSurchargeByClass(const EmeaCargoDocumentInput& in) const;
    double rateReserve(const EmeaCargoDocumentInput& in) const;
    std::vector<std::string> validate(const EmeaCargoDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
