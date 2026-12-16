      * ==================================================================
      * COPYBOOK : INSF03O3 - GULF FLEET INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSF03O3.
           05  INSF-REC-TYPE        PIC X(2).
           05  INSF-INSURED-NO            PIC X(12).
           05  INSF-FLEET-REF             PIC X(16).
           05  INSF-REMARKS               PIC X(120).
           05  INSF-QUANTITY              PIC S9(9) COMP.
           05  INSF-COUNTRY-CODE          PIC X(2).
           05  INSF-PORT-OF-LOADING       PIC X(5).
           05  INSF-CARGO-CLASS           PIC X(4).
           05  INSF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSF-PRIORITY              PIC S9(9) COMP.
           05  INSF-FILLER          PIC X(19).
