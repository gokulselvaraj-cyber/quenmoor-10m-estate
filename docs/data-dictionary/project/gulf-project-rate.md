# Gulf Project Rate

Underwriting authority limits apply to the gulf project rate; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf project rate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| project ref | str | 12 |
| sum insured | dec | 15 |
| line count | int | 5 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| treaty ref | str | 12 |

Owner: Claims team.
