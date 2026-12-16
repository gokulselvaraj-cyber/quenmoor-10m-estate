// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance insured inputs as supplied by the quoting front ends.
struct EmeaReinsuranceInsuredInput {
    std::string insured_no{};
    std::string reinsurance_ref{};
    std::string peril_code{};
    bool lien_flag{};
    double deductible_amount{};
    std::string created_ts{};
    int line_count{};
    int quantity{};
    bool cancelled_flag{};
    double tax_amount{};
};

/// EmeaReinsuranceInsuredRater recalculates emea reinsurance insured before it reaches the ledger.
class EmeaReinsuranceInsuredRater {
public:
    explicit EmeaReinsuranceInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceInsuredInput& in) const;
    double rateLevyByAge(const EmeaReinsuranceInsuredInput& in) const;
    double rateBrokerageByClass(const EmeaReinsuranceInsuredInput& in) const;
    double rateLevyForPeril(const EmeaReinsuranceInsuredInput& in) const;
    double rateReserveByRoute(const EmeaReinsuranceInsuredInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
