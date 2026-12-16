      * ==================================================================
      * COPYBOOK : VESF073D - NORDIC1FLEET VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESF073D.
           05  VESF-REC-TYPE        PIC X(2).
           05  VESF-VESSEL-NO             PIC X(12).
           05  VESF-FLEET-REF             PIC X(16).
           05  VESF-QUANTITY              PIC S9(9) COMP.
           05  VESF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VESF-REMARKS               PIC X(120).
           05  VESF-PERIL-CODE            PIC X(4).
           05  VESF-VESSEL-NAME           PIC X(40).
           05  VESF-VOYAGE-REF            PIC X(16).
           05  VESF-SURVEYOR-REF          PIC X(12).
           05  VESF-FILLER          PIC X(17).
