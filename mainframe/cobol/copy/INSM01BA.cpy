      * ==================================================================
      * COPYBOOK : INSM01BA - APAC MARINE INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSM01BA.
           05  INSM-REC-TYPE        PIC X(2).
           05  INSM-INSPECTION-NO         PIC X(12).
           05  INSM-MARINE-REF            PIC X(12).
           05  INSM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSM-SURVEYOR-REF          PIC X(12).
           05  INSM-COUNTRY-CODE          PIC X(2).
           05  INSM-CREATED-TS            PIC X(26).
           05  INSM-LIEN-FLAG             PIC X.
           05  INSM-QUANTITY              PIC S9(9) COMP.
           05  INSM-TREATY-REF            PIC X(12).
           05  INSM-FILLER          PIC X(38).
