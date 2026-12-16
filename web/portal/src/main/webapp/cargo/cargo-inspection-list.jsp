<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-inspection-list: cargo inspection before it reaches the ledger --%>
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
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(cargoInspection.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoInspection.currencyCode == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInspection.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoInspection.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-inspection.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(cargoInspection.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${cargoInspection.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-inspection.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="inspectionNo">Inspection no</label>
    <input type="text" id="inspectionNo" name="inspectionNo" value="${fn:escapeXml(cargoInspection.inspectionNo)}" />
    <span class="hint"><fmt:message key="hint.inspection-no" /></span>
  </div>
  <c:if test="${cargoInspection.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-inspection.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${cargoInspection.inspectionNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-inspection.inspection-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(cargoInspection.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoInspection.voyageRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInspection.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoInspection.containerCount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInspection.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoInspection.currencyCode == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInspection.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(cargoInspection.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoInspection.vesselName == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInspection.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(cargoInspection.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${cargoInspection.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-inspection.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(cargoInspection.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoInspection.containerCount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoInspection.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(cargoInspection.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
