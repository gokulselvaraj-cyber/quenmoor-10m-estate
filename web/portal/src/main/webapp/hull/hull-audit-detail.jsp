<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-audit-detail: hull audit ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Audit" />
</jsp:include>
<div class="qnm-page qnm-hull-audit">
  <h1>Hull Audit</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Audit no</th>
      <th>Hull ref</th>
      <th>Cargo class</th>
      <th>Line count</th>
      <th>Created ts</th>
      <th>Voyage ref</th>
      <th>Settlement date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullAuditList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.auditNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(hullAudit.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:choose>
    <c:when test="${hullAudit.reserveAmount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullAudit.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullAudit.auditNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-audit.audit-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullAudit.reserveAmount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullAudit.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullAudit.reserveAmount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullAudit.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullAudit.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-audit.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(hullAudit.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(hullAudit.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${hullAudit.auditNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-audit.audit-no.notice" />
    </div>
  </c:if>
  <c:if test="${hullAudit.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-audit.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullAudit.lineCount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullAudit.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullAudit.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-audit.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(hullAudit.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="auditNo">Audit no</label>
    <input type="text" id="auditNo" name="auditNo" value="${fn:escapeXml(hullAudit.auditNo)}" />
    <span class="hint"><fmt:message key="hint.audit-no" /></span>
  </div>
  <c:choose>
    <c:when test="${hullAudit.taxAmount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullAudit.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullAudit.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-audit.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullAudit.auditNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-audit.audit-no.notice" />
    </div>
  </c:if>
  <c:if test="${hullAudit.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-audit.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(hullAudit.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${hullAudit.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-audit.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${hullAudit.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-audit.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${hullAudit.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-audit.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(hullAudit.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${hullAudit.auditNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-audit.audit-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(hullAudit.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:choose>
    <c:when test="${hullAudit.cargoClass == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullAudit.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullAudit.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-audit.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="auditNo">Audit no</label>
    <input type="text" id="auditNo" name="auditNo" value="${fn:escapeXml(hullAudit.auditNo)}" />
    <span class="hint"><fmt:message key="hint.audit-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(hullAudit.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(hullAudit.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${hullAudit.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-audit.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${hullAudit.auditNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-audit.audit-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullAudit.createdTs == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullAudit.createdTs}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
