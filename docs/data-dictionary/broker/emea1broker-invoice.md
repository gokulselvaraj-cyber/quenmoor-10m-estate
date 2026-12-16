# Emea1Broker Invoice

Underwriting authority limits apply to the emea1broker invoice; amounts above the limit go to a referral queue.
The nightly batch picks up open emea1broker invoice records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| broker ref | str | 12 |
| priority | int | 3 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| container count | int | 5 |
| created ts | ts | 26 |
| status code | code | 3 |
| quantity | int | 9 |
| country code | code | 2 |
| line count | int | 5 |
| expiry date | date | 8 |
| effective date | date | 8 |

Owner: Claims team.
