      * ==================================================================
      * COPYBOOK : ALLP049A - BALTIC PROJECT ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLP049A.
           05  ALLP-REC-TYPE        PIC X(2).
           05  ALLP-ALLOCATION-NO         PIC X(12).
           05  ALLP-PROJECT-REF           PIC X(12).
           05  ALLP-SURVEYOR-REF          PIC X(12).
           05  ALLP-UPDATED-TS            PIC X(26).
           05  ALLP-PERIL-CODE            PIC X(4).
           05  ALLP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ALLP-VOYAGE-REF            PIC X(16).
           05  ALLP-LINE-COUNT            PIC S9(9) COMP.
           05  ALLP-VESSEL-NAME           PIC X(40).
           05  ALLP-COUNTRY-CODE          PIC X(2).
           05  ALLP-FILLER          PIC X(38).
