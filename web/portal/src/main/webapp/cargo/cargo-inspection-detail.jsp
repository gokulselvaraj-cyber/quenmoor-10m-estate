<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-inspection-detail: cargo inspection for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Inspection" />
</jsp:include>
<div class="qnm-page qnm-cargo-inspection">
  <h1>Cargo Inspection</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Inspection no</th>
      <th>Cargo ref</th>
      <th>Cancelled flag</th>
      <th>Port of discharge</th>
      <th>Vessel name</th>
      <th>Currency code</th>
      <th>Deductible amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoInspectionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.inspectionNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="inspectionNo">Inspection no</label>
    <input type="text" id="inspectionNo" name="inspectionNo" value="${fn:escapeXml(cargoInspection.inspectionNo)}" />
    <span class="hint"><fmt:message key="hint.inspection-no" /></span>
  </div>
  <c:if test="${cargoInspection.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-inspection.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${cargoInspection.quantity gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-inspection.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="inspectionNo">Inspection no</label>
    <input type="text" id="inspectionNo" name="inspectionNo" value="${fn:escapeXml(cargoInspection.inspectionNo)}" />
    <span class="hint"><fmt:message key="hint.inspection-no" /></span>
  </div>
  <c:if test="${cargoInspection.quantity gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-inspection.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoInspection.containerCount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInspection.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoInspection.cargoRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-inspection.cargo-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="inspectionNo">Inspection no</label>
    <input type="text" id="inspectionNo" name="inspectionNo" value="${fn:escapeXml(cargoInspection.inspectionNo)}" />
    <span class="hint"><fmt:message key="hint.inspection-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(cargoInspection.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${cargoInspection.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-inspection.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${cargoInspection.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-inspection.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(cargoInspection.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(cargoInspection.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${cargoInspection.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-inspection.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${cargoInspection.inspectionNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-inspection.inspection-no.notice" />
    </div>
  </c:if>
  <c:if test="${cargoInspection.cargoRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-inspection.cargo-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoInspection.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-inspection.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoInspection.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-inspection.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoInspection.statusCode == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInspection.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoInspection.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-inspection.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(cargoInspection.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
