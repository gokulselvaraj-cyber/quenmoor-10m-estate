# Baltic1Offshore Exclusion

The nightly batch picks up open baltic1offshore exclusion records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic1offshore exclusion; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| offshore ref | str | 16 |
| peril code | code | 4 |
| created by | str | 12 |
| status code | code | 3 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
