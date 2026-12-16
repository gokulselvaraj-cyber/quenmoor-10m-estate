# Amer1Broker Binder

The nightly batch picks up open amer1broker binder records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer1broker binder; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| broker ref | str | 16 |
| contact email | str | 80 |
| status code | code | 3 |
| quantity | int | 9 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| container count | int | 5 |
| created by | str | 12 |

Owner: Claims team.
