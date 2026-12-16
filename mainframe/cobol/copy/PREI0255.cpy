      * ==================================================================
      * COPYBOOK : PREI0255 - AMER INLAND PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREI0255.
           05  PREI-REC-TYPE        PIC X(2).
           05  PREI-PREMIUM-NO            PIC X(12).
           05  PREI-INLAND-REF            PIC X(10).
           05  PREI-STATUS-CODE           PIC X(3).
           05  PREI-CREATED-BY            PIC X(12).
           05  PREI-INSURED-NAME          PIC X(60).
           05  PREI-COUNTRY-CODE          PIC X(2).
           05  PREI-PRIORITY              PIC S9(9) COMP.
           05  PREI-SURVEYOR-REF          PIC X(12).
           05  PREI-LIEN-FLAG             PIC X.
           05  PREI-FILLER          PIC X(33).
