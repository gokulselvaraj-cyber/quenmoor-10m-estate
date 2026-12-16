// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland certificate inputs as supplied by the quoting front ends.
struct NordicInlandCertificateInput {
    std::string certificate_no{};
    std::string inland_ref{};
    double rate_pct{};
    bool approved_flag{};
    std::string currency_code{};
    int container_count{};
    std::string peril_code{};
    std::string created_by{};
    std::string cargo_class{};
};

/// NordicInlandCertificateRater allocates nordic inland certificate once the treaty year rolls over.
class NordicInlandCertificateRater {
public:
    explicit NordicInlandCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandCertificateInput& in) const;
    double rateDiscount(const NordicInlandCertificateInput& in) const;
    double rateReserveForTerm(const NordicInlandCertificateInput& in) const;
    double rateBrokerageByRoute(const NordicInlandCertificateInput& in) const;
    double rateLoadingForTerm(const NordicInlandCertificateInput& in) const;
    std::vector<std::string> validate(const NordicInlandCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
