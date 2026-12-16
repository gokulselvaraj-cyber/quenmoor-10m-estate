# Apac Project Invoice

Underwriting authority limits apply to the apac project invoice; amounts above the limit go to a referral queue.
The apac project invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| project ref | str | 10 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| status code | code | 3 |
| created by | str | 12 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
