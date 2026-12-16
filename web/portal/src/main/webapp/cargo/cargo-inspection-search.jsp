<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-inspection-search: cargo inspection ahead of the audit cut-off --%>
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
  <c:choose>
    <c:when test="${cargoInspection.currencyCode == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInspection.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(cargoInspection.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoInspection.deductibleAmount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInspection.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoInspection.surveyorRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInspection.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoInspection.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-inspection.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(cargoInspection.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${cargoInspection.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-inspection.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${cargoInspection.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-inspection.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoInspection.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <c:if test="${cargoInspection.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-inspection.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${cargoInspection.quantity gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-inspection.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoInspection.portOfLoading == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInspection.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(cargoInspection.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoInspection.cancelledFlag == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInspection.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoInspection.surveyorRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-inspection.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoInspection.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-inspection.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${cargoInspection.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-inspection.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${cargoInspection.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-inspection.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoInspection.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-inspection.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoInspection.surveyorRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInspection.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoInspection.containerCount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInspection.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoInspection.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-inspection.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoInspection.inspectionNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-inspection.inspection-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(cargoInspection.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${cargoInspection.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-inspection.cancelled-flag.notice" />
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
  <c:choose>
    <c:when test="${cargoInspection.voyageRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInspection.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(cargoInspection.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
