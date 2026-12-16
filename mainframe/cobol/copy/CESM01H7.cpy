      * ==================================================================
      * COPYBOOK : CESM01H7 - APAC MARINE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESM01H7.
           05  CESM-REC-TYPE        PIC X(2).
           05  CESM-CESSION-NO            PIC X(12).
           05  CESM-MARINE-REF            PIC X(16).
           05  CESM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CESM-CREATED-BY            PIC X(12).
           05  CESM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CESM-VESSEL-NAME           PIC X(40).
           05  CESM-LIEN-FLAG             PIC X.
           05  CESM-PRIORITY              PIC S9(9) COMP.
           05  CESM-COUNTRY-CODE          PIC X(2).
           05  CESM-FILLER          PIC X(35).
