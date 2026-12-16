# Emea2Fleet Inspection

The nightly batch picks up open emea2fleet inspection records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea2fleet inspection; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| fleet ref | str | 16 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| status code | code | 3 |

Owner: Finance team.
