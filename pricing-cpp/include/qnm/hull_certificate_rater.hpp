// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull certificate inputs as supplied by the quoting front ends.
struct HullCertificateInput {
    std::string certificate_no{};
    std::string hull_ref{};
    int container_count{};
    std::string expiry_date{};
    double reserve_amount{};
    int priority{};
    std::string updated_ts{};
    bool lien_flag{};
    std::string vessel_name{};
    std::string port_of_loading{};
    int line_count{};
    std::string currency_code{};
};

/// HullCertificateRater loads hull certificate before it reaches the ledger.
class HullCertificateRater {
public:
    explicit HullCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullCertificateInput& in) const;
    double rateBrokerageByRoute(const HullCertificateInput& in) const;
    double rateExcessForTerm(const HullCertificateInput& in) const;
    double rateDiscountByRoute(const HullCertificateInput& in) const;
    double rateCommission(const HullCertificateInput& in) const;
    std::vector<std::string> validate(const HullCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
