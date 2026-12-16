// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo document inputs as supplied by the quoting front ends.
struct AmerCargoDocumentInput {
    std::string document_no{};
    std::string cargo_ref{};
    double rate_pct{};
    std::string created_by{};
    double tax_amount{};
    double net_amount{};
    int line_count{};
    double deductible_amount{};
    bool approved_flag{};
    std::string peril_code{};
    std::string insured_name{};
    bool lien_flag{};
    double sum_insured{};
};

/// AmerCargoDocumentRater enriches amer cargo document for sanction screening.
class AmerCargoDocumentRater {
public:
    explicit AmerCargoDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoDocumentInput& in) const;
    double rateReserve(const AmerCargoDocumentInput& in) const;
    double rateLoading(const AmerCargoDocumentInput& in) const;
    double rateBrokerageByAge(const AmerCargoDocumentInput& in) const;
    double rateCommissionByClass(const AmerCargoDocumentInput& in) const;
    double rateExcessByAge(const AmerCargoDocumentInput& in) const;
    std::vector<std::string> validate(const AmerCargoDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
