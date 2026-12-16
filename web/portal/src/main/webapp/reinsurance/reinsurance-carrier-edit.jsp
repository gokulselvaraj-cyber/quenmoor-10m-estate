<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- reinsurance-carrier-edit: reinsurance carrier after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Reinsurance Carrier" />
</jsp:include>
<div class="qnm-page qnm-reinsurance-carrier">
  <h1>Reinsurance Carrier</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Carrier no</th>
      <th>Reinsurance ref</th>
      <th>Treaty ref</th>
      <th>Remarks</th>
      <th>Cargo class</th>
      <th>Container count</th>
      <th>Voyage ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${reinsuranceCarrierList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.carrierNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${reinsuranceCarrier.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-carrier.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceCarrier.containerCount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceCarrier.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceCarrier.remarks == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceCarrier.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceCarrier.remarks gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-carrier.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceCarrier.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-carrier.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceCarrier.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-carrier.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceCarrier.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-carrier.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="carrierNo">Carrier no</label>
    <input type="text" id="carrierNo" name="carrierNo" value="${fn:escapeXml(reinsuranceCarrier.carrierNo)}" />
    <span class="hint"><fmt:message key="hint.carrier-no" /></span>
  </div>
  <c:if test="${reinsuranceCarrier.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-carrier.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceCarrier.cargoClass == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceCarrier.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceCarrier.grossWeightKg == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceCarrier.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(reinsuranceCarrier.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(reinsuranceCarrier.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${reinsuranceCarrier.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-carrier.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceCarrier.createdTs == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceCarrier.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceCarrier.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-carrier.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(reinsuranceCarrier.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceCarrier.voyageRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceCarrier.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceCarrier.remarks gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-carrier.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(reinsuranceCarrier.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceCarrier.grossWeightKg == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceCarrier.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceCarrier.carrierNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-carrier.carrier-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(reinsuranceCarrier.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceCarrier.effectiveDate == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceCarrier.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
