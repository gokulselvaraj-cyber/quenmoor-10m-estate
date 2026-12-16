// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project document inputs as supplied by the quoting front ends.
struct ApacProjectDocumentInput {
    std::string document_no{};
    std::string project_ref{};
    int quantity{};
    std::string created_ts{};
    double net_amount{};
    std::string surveyor_ref{};
    std::string currency_code{};
    double reserve_amount{};
    std::string remarks{};
};

/// ApacProjectDocumentRater archives apac project document after the broker amends the slip.
class ApacProjectDocumentRater {
public:
    explicit ApacProjectDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectDocumentInput& in) const;
    double rateDiscountByAge(const ApacProjectDocumentInput& in) const;
    double rateExcessByRoute(const ApacProjectDocumentInput& in) const;
    double rateReserve(const ApacProjectDocumentInput& in) const;
    double rateLoadingForPeril(const ApacProjectDocumentInput& in) const;
    std::vector<std::string> validate(const ApacProjectDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
