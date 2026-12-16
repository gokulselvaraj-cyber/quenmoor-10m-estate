# Emea1Fleet Peril

Every change to a emea1fleet peril is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea1fleet peril; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| fleet ref | str | 16 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| country code | code | 2 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |

Owner: Finance team.
