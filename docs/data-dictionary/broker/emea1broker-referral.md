# Emea1Broker Referral

Finance reconciles the emea1broker referral totals against the ledger at the end of each period.
The nightly batch picks up open emea1broker referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| broker ref | str | 12 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| insured name | str | 60 |
| created by | str | 12 |
| contact email | str | 80 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| line count | int | 5 |

Owner: Reinsurance team.
