      * ==================================================================
      * COPYBOOK : AUDM06F8 - AMER1MARINE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDM06F8.
           05  AUDM-REC-TYPE        PIC X(2).
           05  AUDM-AUDIT-NO              PIC X(12).
           05  AUDM-MARINE-REF            PIC X(10).
           05  AUDM-LIEN-FLAG             PIC X.
           05  AUDM-INSURED-NAME          PIC X(60).
           05  AUDM-PERIL-CODE            PIC X(4).
           05  AUDM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  AUDM-SURVEYOR-REF          PIC X(12).
           05  AUDM-CREATED-BY            PIC X(12).
           05  AUDM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  AUDM-PRIORITY              PIC S9(9) COMP.
           05  AUDM-FILLER          PIC X(36).
