# Iberia Marine Insured

Underwriting authority limits apply to the iberia marine insured; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia marine insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| marine ref | str | 10 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| port of discharge | str | 5 |
| line count | int | 5 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
