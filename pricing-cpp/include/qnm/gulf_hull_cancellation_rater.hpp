// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf hull cancellation inputs as supplied by the quoting front ends.
struct GulfHullCancellationInput {
    std::string cancellation_no{};
    std::string hull_ref{};
    double net_amount{};
    std::string voyage_ref{};
    std::string treaty_ref{};
    int container_count{};
    std::string contact_email{};
    double gross_amount{};
    double rate_pct{};
    std::string port_of_loading{};
    bool lien_flag{};
    std::string remarks{};
};

/// GulfHullCancellationRater loads gulf hull cancellation for sanction screening.
class GulfHullCancellationRater {
public:
    explicit GulfHullCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfHullCancellationInput& in) const;
    double rateSurchargeByClass(const GulfHullCancellationInput& in) const;
    double rateDiscountByAge(const GulfHullCancellationInput& in) const;
    double rateCommissionForPeril(const GulfHullCancellationInput& in) const;
    double rateCommissionByClass(const GulfHullCancellationInput& in) const;
    double rateLoadingForPeril(const GulfHullCancellationInput& in) const;
    double rateLoadingByAge(const GulfHullCancellationInput& in) const;
    std::vector<std::string> validate(const GulfHullCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
