<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-bordereau-detail: marine bordereau before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Bordereau" />
</jsp:include>
<div class="qnm-page qnm-marine-bordereau">
  <h1>Marine Bordereau</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Bordereau no</th>
      <th>Marine ref</th>
      <th>Priority</th>
      <th>Port of discharge</th>
      <th>Voyage ref</th>
      <th>Cargo class</th>
      <th>Updated ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineBordereauList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.bordereauNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${marineBordereau.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-bordereau.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(marineBordereau.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${marineBordereau.marineRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-bordereau.marine-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineBordereau.bordereauNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-bordereau.bordereau-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineBordereau.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-bordereau.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${marineBordereau.bordereauNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-bordereau.bordereau-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineBordereau.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-bordereau.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(marineBordereau.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${marineBordereau.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-bordereau.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(marineBordereau.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${marineBordereau.marineRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-bordereau.marine-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineBordereau.portOfDischarge == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineBordereau.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineBordereau.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-bordereau.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${marineBordereau.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-bordereau.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(marineBordereau.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${marineBordereau.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-bordereau.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${marineBordereau.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-bordereau.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(marineBordereau.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(marineBordereau.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${marineBordereau.bordereauNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-bordereau.bordereau-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(marineBordereau.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:choose>
    <c:when test="${marineBordereau.lineCount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineBordereau.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(marineBordereau.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:choose>
    <c:when test="${marineBordereau.voyageRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineBordereau.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineBordereau.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-bordereau.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${marineBordereau.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-bordereau.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${marineBordereau.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-bordereau.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineBordereau.effectiveDate == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineBordereau.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineBordereau.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-bordereau.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineBordereau.priority gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-bordereau.priority.notice" />
    </div>
  </c:if>
  <c:if test="${marineBordereau.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-bordereau.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineBordereau.createdBy == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineBordereau.createdBy}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
