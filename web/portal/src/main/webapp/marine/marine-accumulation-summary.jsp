<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-accumulation-summary: marine accumulation after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Accumulation" />
</jsp:include>
<div class="qnm-page qnm-marine-accumulation">
  <h1>Marine Accumulation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Accumulation no</th>
      <th>Marine ref</th>
      <th>Settlement date</th>
      <th>Updated ts</th>
      <th>Country code</th>
      <th>Deductible amount</th>
      <th>Contact email</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineAccumulationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.accumulationNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${marineAccumulation.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-accumulation.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(marineAccumulation.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(marineAccumulation.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${marineAccumulation.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-accumulation.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineAccumulation.accumulationNo == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineAccumulation.accumulationNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(marineAccumulation.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${marineAccumulation.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-accumulation.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(marineAccumulation.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(marineAccumulation.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${marineAccumulation.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-accumulation.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${marineAccumulation.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-accumulation.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${marineAccumulation.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-accumulation.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${marineAccumulation.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-accumulation.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${marineAccumulation.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-accumulation.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="accumulationNo">Accumulation no</label>
    <input type="text" id="accumulationNo" name="accumulationNo" value="${fn:escapeXml(marineAccumulation.accumulationNo)}" />
    <span class="hint"><fmt:message key="hint.accumulation-no" /></span>
  </div>
  <c:choose>
    <c:when test="${marineAccumulation.insuredName == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineAccumulation.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineAccumulation.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-accumulation.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineAccumulation.vesselName == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineAccumulation.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineAccumulation.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-accumulation.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineAccumulation.contactEmail == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineAccumulation.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineAccumulation.insuredName == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineAccumulation.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineAccumulation.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-accumulation.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${marineAccumulation.accumulationNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-accumulation.accumulation-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(marineAccumulation.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${marineAccumulation.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-accumulation.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(marineAccumulation.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${marineAccumulation.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-accumulation.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineAccumulation.vesselName == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineAccumulation.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(marineAccumulation.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(marineAccumulation.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${marineAccumulation.taxAmount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineAccumulation.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(marineAccumulation.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${marineAccumulation.marineRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineAccumulation.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(marineAccumulation.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${marineAccumulation.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-accumulation.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marineAccumulation.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-accumulation.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(marineAccumulation.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${marineAccumulation.deductibleAmount == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineAccumulation.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(marineAccumulation.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
