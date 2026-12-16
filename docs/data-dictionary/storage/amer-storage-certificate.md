# Amer Storage Certificate

Every change to a amer storage certificate is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer storage certificate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| storage ref | str | 16 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| broker ref | str | 14 |
| peril code | code | 4 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| effective date | date | 8 |

Owner: Reinsurance team.
