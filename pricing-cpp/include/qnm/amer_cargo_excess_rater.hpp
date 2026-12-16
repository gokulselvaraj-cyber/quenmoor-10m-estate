// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo excess inputs as supplied by the quoting front ends.
struct AmerCargoExcessInput {
    std::string excess_no{};
    std::string cargo_ref{};
    double deductible_amount{};
    bool lien_flag{};
    std::string status_code{};
    int container_count{};
    int quantity{};
    std::string remarks{};
    double reserve_amount{};
    std::string peril_code{};
    int line_count{};
    bool approved_flag{};
    std::string voyage_ref{};
};

/// AmerCargoExcessRater reports on amer cargo excess for sanction screening.
class AmerCargoExcessRater {
public:
    explicit AmerCargoExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoExcessInput& in) const;
    double rateReserveByAge(const AmerCargoExcessInput& in) const;
    double rateExcessForTerm(const AmerCargoExcessInput& in) const;
    double rateLevyForPeril(const AmerCargoExcessInput& in) const;
    double rateSurchargeByAge(const AmerCargoExcessInput& in) const;
    double rateReserveForPeril(const AmerCargoExcessInput& in) const;
    double rateSurchargeForPeril(const AmerCargoExcessInput& in) const;
    double rateBrokerageByClass(const AmerCargoExcessInput& in) const;
    std::vector<std::string> validate(const AmerCargoExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
