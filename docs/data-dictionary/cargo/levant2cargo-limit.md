# Levant2Cargo Limit

The nightly batch picks up open levant2cargo limit records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant2cargo limit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| cargo ref | str | 16 |
| approved flag | bool | 1 |
| priority | int | 3 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| line count | int | 5 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| port of loading | str | 5 |

Owner: Underwriting team.
