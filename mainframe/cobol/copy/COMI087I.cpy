      * ==================================================================
      * COPYBOOK : COMI087I - GULF1INLAND COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMI087I.
           05  COMI-REC-TYPE        PIC X(2).
           05  COMI-COMMISSION-NO         PIC X(12).
           05  COMI-INLAND-REF            PIC X(16).
           05  COMI-PORT-OF-LOADING       PIC X(5).
           05  COMI-REMARKS               PIC X(120).
           05  COMI-CANCELLED-FLAG        PIC X.
           05  COMI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COMI-CREATED-BY            PIC X(12).
           05  COMI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMI-PERIL-CODE            PIC X(4).
           05  COMI-COUNTRY-CODE          PIC X(2).
           05  COMI-TREATY-REF            PIC X(12).
           05  COMI-SURVEYOR-REF          PIC X(12).
           05  COMI-FILLER          PIC X(22).
