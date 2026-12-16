<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-fleet-exclusion-list: emea fleet exclusion for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Fleet Exclusion" />
</jsp:include>
<div class="qnm-page qnm-emea-fleet-exclusion">
  <h1>Emea Fleet Exclusion</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Exclusion no</th>
      <th>Fleet ref</th>
      <th>Insured name</th>
      <th>Cargo class</th>
      <th>Vessel name</th>
      <th>Contact email</th>
      <th>Status code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaFleetExclusionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.exclusionNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${emeaFleetExclusion.contactEmail == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaFleetExclusion.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaFleetExclusion.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-fleet-exclusion.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${emeaFleetExclusion.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-fleet-exclusion.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaFleetExclusion.contactEmail == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaFleetExclusion.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaFleetExclusion.fleetRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaFleetExclusion.fleetRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaFleetExclusion.insuredName == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaFleetExclusion.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaFleetExclusion.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-fleet-exclusion.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${emeaFleetExclusion.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-fleet-exclusion.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaFleetExclusion.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-fleet-exclusion.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(emeaFleetExclusion.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="exclusionNo">Exclusion no</label>
    <input type="text" id="exclusionNo" name="exclusionNo" value="${fn:escapeXml(emeaFleetExclusion.exclusionNo)}" />
    <span class="hint"><fmt:message key="hint.exclusion-no" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaFleetExclusion.priority == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaFleetExclusion.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaFleetExclusion.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-fleet-exclusion.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaFleetExclusion.insuredName == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaFleetExclusion.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaFleetExclusion.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-fleet-exclusion.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaFleetExclusion.approvedFlag == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaFleetExclusion.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(emeaFleetExclusion.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaFleetExclusion.fleetRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaFleetExclusion.fleetRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(emeaFleetExclusion.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaFleetExclusion.approvedFlag == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaFleetExclusion.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaFleetExclusion.insuredName == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaFleetExclusion.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaFleetExclusion.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-fleet-exclusion.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaFleetExclusion.priority == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaFleetExclusion.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaFleetExclusion.currencyCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaFleetExclusion.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaFleetExclusion.insuredName == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaFleetExclusion.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaFleetExclusion.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-fleet-exclusion.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${emeaFleetExclusion.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-fleet-exclusion.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(emeaFleetExclusion.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${emeaFleetExclusion.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-fleet-exclusion.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${emeaFleetExclusion.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-fleet-exclusion.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(emeaFleetExclusion.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${emeaFleetExclusion.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-fleet-exclusion.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(emeaFleetExclusion.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="exclusionNo">Exclusion no</label>
    <input type="text" id="exclusionNo" name="exclusionNo" value="${fn:escapeXml(emeaFleetExclusion.exclusionNo)}" />
    <span class="hint"><fmt:message key="hint.exclusion-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(emeaFleetExclusion.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaFleetExclusion.fleetRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaFleetExclusion.fleetRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
