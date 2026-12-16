# Emea2Fleet Exclusion

Underwriting authority limits apply to the emea2fleet exclusion; amounts above the limit go to a referral queue.
Every change to a emea2fleet exclusion is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| fleet ref | str | 10 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
