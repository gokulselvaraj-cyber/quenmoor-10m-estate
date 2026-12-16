// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore bordereau inputs as supplied by the quoting front ends.
struct ApacOffshoreBordereauInput {
    std::string bordereau_no{};
    std::string offshore_ref{};
    std::string treaty_ref{};
    std::string settlement_date{};
    double reserve_amount{};
    std::string port_of_discharge{};
    bool lien_flag{};
    std::string remarks{};
    int container_count{};
    std::string contact_email{};
    double gross_amount{};
};

/// ApacOffshoreBordereauRater reports on apac offshore bordereau before it reaches the ledger.
class ApacOffshoreBordereauRater {
public:
    explicit ApacOffshoreBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreBordereauInput& in) const;
    double rateReserveByAge(const ApacOffshoreBordereauInput& in) const;
    double rateLevyByClass(const ApacOffshoreBordereauInput& in) const;
    double rateLevyByAge(const ApacOffshoreBordereauInput& in) const;
    double rateExcessForPeril(const ApacOffshoreBordereauInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
