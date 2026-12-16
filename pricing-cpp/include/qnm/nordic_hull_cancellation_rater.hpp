// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull cancellation inputs as supplied by the quoting front ends.
struct NordicHullCancellationInput {
    std::string cancellation_no{};
    std::string hull_ref{};
    std::string voyage_ref{};
    std::string status_code{};
    std::string effective_date{};
    std::string contact_email{};
    int line_count{};
    double reserve_amount{};
    std::string vessel_name{};
    double sum_insured{};
    bool cancelled_flag{};
    double deductible_amount{};
    std::string expiry_date{};
    std::string created_by{};
};

/// NordicHullCancellationRater reports on nordic hull cancellation when the vessel changes flag.
class NordicHullCancellationRater {
public:
    explicit NordicHullCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullCancellationInput& in) const;
    double rateExcess(const NordicHullCancellationInput& in) const;
    double rateLevyByClass(const NordicHullCancellationInput& in) const;
    double rateCommissionByRoute(const NordicHullCancellationInput& in) const;
    double rateSurcharge(const NordicHullCancellationInput& in) const;
    double rateCommissionForTerm(const NordicHullCancellationInput& in) const;
    double rateLevyByRoute(const NordicHullCancellationInput& in) const;
    double rateSurchargeForPeril(const NordicHullCancellationInput& in) const;
    double rateSurchargeByRoute(const NordicHullCancellationInput& in) const;
    double rateLevyForTerm(const NordicHullCancellationInput& in) const;
    double rateLoadingForTerm(const NordicHullCancellationInput& in) const;
    std::vector<std::string> validate(const NordicHullCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
