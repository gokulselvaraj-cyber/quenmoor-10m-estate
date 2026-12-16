# Emea2Offshore Insured

The nightly batch picks up open emea2offshore insured records and carries them into the bordereau extract.
Every change to a emea2offshore insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| offshore ref | str | 12 |
| cargo class | code | 4 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
