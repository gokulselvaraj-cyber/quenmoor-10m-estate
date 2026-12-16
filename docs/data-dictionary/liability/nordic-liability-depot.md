# Nordic Liability Depot

The nightly batch picks up open nordic liability depot records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic liability depot; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| liability ref | str | 10 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| line count | int | 5 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| remarks | str | 120 |

Owner: Reinsurance team.
