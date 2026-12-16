<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-insured-list: transit insured before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Insured" />
</jsp:include>
<div class="qnm-page qnm-transit-insured">
  <h1>Transit Insured</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Insured no</th>
      <th>Transit ref</th>
      <th>Remarks</th>
      <th>Effective date</th>
      <th>Settlement date</th>
      <th>Created by</th>
      <th>Surveyor ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitInsuredList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.insuredNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${transitInsured.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-insured.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${transitInsured.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-insured.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(transitInsured.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${transitInsured.remarks gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-insured.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(transitInsured.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${transitInsured.insuredNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-insured.insured-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitInsured.approvedFlag == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitInsured.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(transitInsured.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${transitInsured.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-insured.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitInsured.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-insured.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitInsured.remarks gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-insured.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(transitInsured.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(transitInsured.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${transitInsured.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-insured.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(transitInsured.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(transitInsured.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(transitInsured.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${transitInsured.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-insured.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${transitInsured.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-insured.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${transitInsured.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-insured.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitInsured.insuredNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-insured.insured-no.notice" />
    </div>
  </c:if>
  <c:if test="${transitInsured.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-insured.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${transitInsured.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-insured.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitInsured.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-insured.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${transitInsured.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-insured.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitInsured.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-insured.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${transitInsured.transitRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-insured.transit-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitInsured.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-insured.settlement-date.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
