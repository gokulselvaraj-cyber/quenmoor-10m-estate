# Gulf Project Recovery

The nightly batch picks up open gulf project recovery records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf project recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| project ref | str | 10 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| line count | int | 5 |
| created by | str | 12 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| contact email | str | 80 |

Owner: Reinsurance team.
