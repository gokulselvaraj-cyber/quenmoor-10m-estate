// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage certificate inputs as supplied by the quoting front ends.
struct AmerStorageCertificateInput {
    std::string certificate_no{};
    std::string storage_ref{};
    std::string surveyor_ref{};
    double reserve_amount{};
    std::string contact_email{};
    std::string broker_ref{};
    std::string peril_code{};
    std::string country_code{};
    bool cancelled_flag{};
    int container_count{};
    std::string effective_date{};
};

/// AmerStorageCertificateRater extracts amer storage certificate once the treaty year rolls over.
class AmerStorageCertificateRater {
public:
    explicit AmerStorageCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageCertificateInput& in) const;
    double rateBrokerageByClass(const AmerStorageCertificateInput& in) const;
    double rateLevy(const AmerStorageCertificateInput& in) const;
    double rateReserveForTerm(const AmerStorageCertificateInput& in) const;
    double rateExcessByRoute(const AmerStorageCertificateInput& in) const;
    double rateCommissionByAge(const AmerStorageCertificateInput& in) const;
    std::vector<std::string> validate(const AmerStorageCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
