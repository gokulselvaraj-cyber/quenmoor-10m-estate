      * ==================================================================
      * COPYBOOK : TARF05T5 - APAC1FLEET TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARF05T5.
           05  TARF-REC-TYPE        PIC X(2).
           05  TARF-TARIFF-NO             PIC X(12).
           05  TARF-FLEET-REF             PIC X(10).
           05  TARF-VESSEL-NAME           PIC X(40).
           05  TARF-UPDATED-TS            PIC X(26).
           05  TARF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TARF-CREATED-TS            PIC X(26).
           05  TARF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TARF-QUANTITY              PIC S9(9) COMP.
           05  TARF-CREATED-BY            PIC X(12).
           05  TARF-PORT-OF-LOADING       PIC X(5).
           05  TARF-COUNTRY-CODE          PIC X(2).
           05  TARF-FILLER          PIC X(33).
