# Emea2Transit Document

Finance reconciles the emea2transit document totals against the ledger at the end of each period.
The nightly batch picks up open emea2transit document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| transit ref | str | 16 |
| country code | code | 2 |
| peril code | code | 4 |
| priority | int | 3 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| insured name | str | 60 |
| container count | int | 5 |
| port of loading | str | 5 |

Owner: Claims team.
