<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-endorsement-edit: fleet endorsement once the treaty year rolls over --%>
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
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(fleetEndorsement.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${fleetEndorsement.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-endorsement.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${fleetEndorsement.endorsementNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-endorsement.endorsement-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetEndorsement.fleetRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetEndorsement.fleetRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetEndorsement.endorsementNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-endorsement.endorsement-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetEndorsement.endorsementNo == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetEndorsement.endorsementNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetEndorsement.cargoClass == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetEndorsement.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetEndorsement.settlementDate == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetEndorsement.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetEndorsement.endorsementNo == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetEndorsement.endorsementNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(fleetEndorsement.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${fleetEndorsement.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-endorsement.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${fleetEndorsement.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-endorsement.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetEndorsement.lienFlag == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetEndorsement.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetEndorsement.fleetRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetEndorsement.fleetRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetEndorsement.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-endorsement.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(fleetEndorsement.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${fleetEndorsement.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-endorsement.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetEndorsement.statusCode == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetEndorsement.statusCode}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
