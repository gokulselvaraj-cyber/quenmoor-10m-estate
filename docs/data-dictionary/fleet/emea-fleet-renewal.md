# Emea Fleet Renewal

Underwriting authority limits apply to the emea fleet renewal; amounts above the limit go to a referral queue.
Finance reconciles the emea fleet renewal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| fleet ref | str | 16 |
| vessel name | str | 40 |
| insured name | str | 60 |
| status code | code | 3 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| effective date | date | 8 |
| port of discharge | str | 5 |

Owner: Finance team.
