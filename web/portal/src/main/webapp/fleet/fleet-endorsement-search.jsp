<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-endorsement-search: fleet endorsement for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Endorsement" />
</jsp:include>
<div class="qnm-page qnm-fleet-endorsement">
  <h1>Fleet Endorsement</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Endorsement no</th>
      <th>Fleet ref</th>
      <th>Surveyor ref</th>
      <th>Cargo class</th>
      <th>Priority</th>
      <th>Tax amount</th>
      <th>Country code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetEndorsementList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.endorsementNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.countryCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(fleetEndorsement.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${fleetEndorsement.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-endorsement.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(fleetEndorsement.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${fleetEndorsement.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-endorsement.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${fleetEndorsement.endorsementNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-endorsement.endorsement-no.notice" />
    </div>
  </c:if>
  <c:if test="${fleetEndorsement.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-endorsement.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetEndorsement.fleetRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-endorsement.fleet-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetEndorsement.endorsementNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-endorsement.endorsement-no.notice" />
    </div>
  </c:if>
  <c:if test="${fleetEndorsement.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-endorsement.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetEndorsement.updatedTs == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetEndorsement.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetEndorsement.endorsementNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-endorsement.endorsement-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetEndorsement.voyageRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetEndorsement.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetEndorsement.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-endorsement.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetEndorsement.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-endorsement.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(fleetEndorsement.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${fleetEndorsement.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-endorsement.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(fleetEndorsement.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetEndorsement.settlementDate == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetEndorsement.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(fleetEndorsement.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetEndorsement.fleetRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetEndorsement.fleetRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetEndorsement.effectiveDate == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetEndorsement.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetEndorsement.effectiveDate == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetEndorsement.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetEndorsement.endorsementNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-endorsement.endorsement-no.notice" />
    </div>
  </c:if>
  <c:if test="${fleetEndorsement.priority gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-endorsement.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetEndorsement.lienFlag == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetEndorsement.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetEndorsement.endorsementNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-endorsement.endorsement-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(fleetEndorsement.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(fleetEndorsement.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(fleetEndorsement.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(fleetEndorsement.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${fleetEndorsement.priority gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-endorsement.priority.notice" />
    </div>
  </c:if>
  <c:if test="${fleetEndorsement.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-endorsement.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(fleetEndorsement.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${fleetEndorsement.priority gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-endorsement.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetEndorsement.priority == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetEndorsement.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetEndorsement.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-endorsement.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${fleetEndorsement.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-endorsement.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetEndorsement.lienFlag == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetEndorsement.lienFlag}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
