// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull certificate inputs as supplied by the quoting front ends.
struct IberiaHullCertificateInput {
    std::string certificate_no{};
    std::string hull_ref{};
    std::string cargo_class{};
    int line_count{};
    int priority{};
    std::string created_by{};
    double gross_amount{};
    std::string expiry_date{};
    double net_amount{};
    std::string created_ts{};
};

/// IberiaHullCertificateRater screens iberia hull certificate for the claims handler queue.
class IberiaHullCertificateRater {
public:
    explicit IberiaHullCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullCertificateInput& in) const;
    double rateCommissionByClass(const IberiaHullCertificateInput& in) const;
    double rateDiscountByAge(const IberiaHullCertificateInput& in) const;
    double rateDiscountByRoute(const IberiaHullCertificateInput& in) const;
    double rateReserveForTerm(const IberiaHullCertificateInput& in) const;
    std::vector<std::string> validate(const IberiaHullCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
