      * ==================================================================
      * COPYBOOK : TARF04P5 - LEVANT FLEET TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARF04P5.
           05  TARF-REC-TYPE        PIC X(2).
           05  TARF-TARIFF-NO             PIC X(12).
           05  TARF-FLEET-REF             PIC X(10).
           05  TARF-CREATED-BY            PIC X(12).
           05  TARF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARF-STATUS-CODE           PIC X(3).
           05  TARF-INSURED-NAME          PIC X(60).
           05  TARF-APPROVED-FLAG         PIC X.
           05  TARF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARF-CANCELLED-FLAG        PIC X.
           05  TARF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TARF-EFFECTIVE-DATE        PIC 9(8).
           05  TARF-EFFECTIVE-DATE-R REDEFINES TARF-EFFECTIVE-DATE.
               10  TARF-YYYY  PIC 9(4).
               10  TARF-MM    PIC 99.
               10  TARF-DD    PIC 99.
           05  TARF-LINE-COUNT            PIC S9(9) COMP.
           05  TARF-FILLER          PIC X(33).
