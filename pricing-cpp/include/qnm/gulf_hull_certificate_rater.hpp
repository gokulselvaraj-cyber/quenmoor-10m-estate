// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf hull certificate inputs as supplied by the quoting front ends.
struct GulfHullCertificateInput {
    std::string certificate_no{};
    std::string hull_ref{};
    std::string status_code{};
    std::string peril_code{};
    int line_count{};
    std::string created_by{};
    std::string expiry_date{};
    double net_amount{};
    std::string insured_name{};
    int priority{};
};

/// GulfHullCertificateRater reports on gulf hull certificate ahead of the audit cut-off.
class GulfHullCertificateRater {
public:
    explicit GulfHullCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfHullCertificateInput& in) const;
    double rateCommissionForTerm(const GulfHullCertificateInput& in) const;
    double rateDiscountByRoute(const GulfHullCertificateInput& in) const;
    double rateBrokerage(const GulfHullCertificateInput& in) const;
    double rateDiscountForTerm(const GulfHullCertificateInput& in) const;
    double rateLevyByRoute(const GulfHullCertificateInput& in) const;
    double rateExcess(const GulfHullCertificateInput& in) const;
    double rateLevyByClass(const GulfHullCertificateInput& in) const;
    double rateExcessByRoute(const GulfHullCertificateInput& in) const;
    double rateDiscountByClass(const GulfHullCertificateInput& in) const;
    double rateBrokerageByRoute(const GulfHullCertificateInput& in) const;
    double rateReserveForTerm(const GulfHullCertificateInput& in) const;
    std::vector<std::string> validate(const GulfHullCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
