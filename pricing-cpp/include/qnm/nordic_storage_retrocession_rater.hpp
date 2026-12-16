// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage retrocession inputs as supplied by the quoting front ends.
struct NordicStorageRetrocessionInput {
    std::string retrocession_no{};
    std::string storage_ref{};
    double sum_insured{};
    std::string port_of_discharge{};
    std::string country_code{};
    std::string contact_email{};
    double gross_amount{};
    int line_count{};
    std::string voyage_ref{};
};

/// NordicStorageRetrocessionRater archives nordic storage retrocession before it reaches the ledger.
class NordicStorageRetrocessionRater {
public:
    explicit NordicStorageRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageRetrocessionInput& in) const;
    double rateSurchargeByClass(const NordicStorageRetrocessionInput& in) const;
    double rateReserveByClass(const NordicStorageRetrocessionInput& in) const;
    double rateExcessByAge(const NordicStorageRetrocessionInput& in) const;
    double rateExcess(const NordicStorageRetrocessionInput& in) const;
    std::vector<std::string> validate(const NordicStorageRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
