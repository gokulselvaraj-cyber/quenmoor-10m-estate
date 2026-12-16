<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-marine-bordereau-list: emea marine bordereau after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Marine Bordereau" />
</jsp:include>
<div class="qnm-page qnm-emea-marine-bordereau">
  <h1>Emea Marine Bordereau</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Bordereau no</th>
      <th>Marine ref</th>
      <th>Rate pct</th>
      <th>Peril code</th>
      <th>Priority</th>
      <th>Surveyor ref</th>
      <th>Treaty ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaMarineBordereauList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.bordereauNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaMarineBordereau.bordereauNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-bordereau.bordereau-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(emeaMarineBordereau.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="bordereauNo">Bordereau no</label>
    <input type="text" id="bordereauNo" name="bordereauNo" value="${fn:escapeXml(emeaMarineBordereau.bordereauNo)}" />
    <span class="hint"><fmt:message key="hint.bordereau-no" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaMarineBordereau.bordereauNo == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineBordereau.bordereauNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaMarineBordereau.surveyorRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineBordereau.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaMarineBordereau.currencyCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineBordereau.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaMarineBordereau.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-bordereau.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineBordereau.marineRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-bordereau.marine-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineBordereau.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-bordereau.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineBordereau.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-bordereau.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaMarineBordereau.ratePct == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineBordereau.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaMarineBordereau.priority gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-bordereau.priority.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineBordereau.bordereauNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-bordereau.bordereau-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(emeaMarineBordereau.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${emeaMarineBordereau.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-bordereau.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineBordereau.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-bordereau.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineBordereau.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-bordereau.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaMarineBordereau.bordereauNo == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineBordereau.bordereauNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaMarineBordereau.treatyRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineBordereau.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaMarineBordereau.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-bordereau.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(emeaMarineBordereau.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${emeaMarineBordereau.priority gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-bordereau.priority.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineBordereau.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-bordereau.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(emeaMarineBordereau.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(emeaMarineBordereau.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${emeaMarineBordereau.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-bordereau.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(emeaMarineBordereau.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${emeaMarineBordereau.bordereauNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-bordereau.bordereau-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(emeaMarineBordereau.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${emeaMarineBordereau.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-bordereau.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaMarineBordereau.priority == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineBordereau.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaMarineBordereau.priority gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-marine-bordereau.priority.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineBordereau.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-bordereau.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${emeaMarineBordereau.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-marine-bordereau.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(emeaMarineBordereau.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${emeaMarineBordereau.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-marine-bordereau.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaMarineBordereau.bordereauNo == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaMarineBordereau.bordereauNo}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
