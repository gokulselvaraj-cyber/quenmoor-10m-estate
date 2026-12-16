# Emea2Offshore Voyage

Underwriting authority limits apply to the emea2offshore voyage; amounts above the limit go to a referral queue.
The nightly batch picks up open emea2offshore voyage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| offshore ref | str | 12 |
| container count | int | 5 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| status code | code | 3 |
| effective date | date | 8 |
| country code | code | 2 |

Owner: Operations team.
