<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-exposure-edit: fleet exposure for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Exposure" />
</jsp:include>
<div class="qnm-page qnm-fleet-exposure">
  <h1>Fleet Exposure</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Exposure no</th>
      <th>Fleet ref</th>
      <th>Effective date</th>
      <th>Settlement date</th>
      <th>Insured name</th>
      <th>Created ts</th>
      <th>Contact email</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetExposureList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.exposureNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(fleetExposure.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(fleetExposure.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${fleetExposure.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-exposure.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetExposure.exposureNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetExposure.exposureNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetExposure.exposureNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-exposure.exposure-no.notice" />
    </div>
  </c:if>
  <c:if test="${fleetExposure.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-exposure.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(fleetExposure.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetExposure.fleetRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetExposure.fleetRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetExposure.insuredName == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetExposure.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(fleetExposure.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(fleetExposure.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetExposure.treatyRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetExposure.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetExposure.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-exposure.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetExposure.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-exposure.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="exposureNo">Exposure no</label>
    <input type="text" id="exposureNo" name="exposureNo" value="${fn:escapeXml(fleetExposure.exposureNo)}" />
    <span class="hint"><fmt:message key="hint.exposure-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="exposureNo">Exposure no</label>
    <input type="text" id="exposureNo" name="exposureNo" value="${fn:escapeXml(fleetExposure.exposureNo)}" />
    <span class="hint"><fmt:message key="hint.exposure-no" /></span>
  </div>
  <c:if test="${fleetExposure.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-exposure.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${fleetExposure.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-exposure.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetExposure.fleetRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetExposure.fleetRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
