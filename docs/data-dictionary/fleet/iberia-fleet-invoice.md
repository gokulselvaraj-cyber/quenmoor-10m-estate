# Iberia Fleet Invoice

Underwriting authority limits apply to the iberia fleet invoice; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia fleet invoice records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| fleet ref | str | 16 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| container count | int | 5 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| line count | int | 5 |

Owner: Underwriting team.
