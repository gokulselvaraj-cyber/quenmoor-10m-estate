<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- reinsurance-carrier-detail: reinsurance carrier once the treaty year rolls over --%>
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
  <c:if test="${reinsuranceCarrier.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-carrier.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceCarrier.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-carrier.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(reinsuranceCarrier.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${reinsuranceCarrier.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-carrier.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceCarrier.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-carrier.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(reinsuranceCarrier.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${reinsuranceCarrier.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-carrier.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceCarrier.reinsuranceRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceCarrier.reinsuranceRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceCarrier.carrierNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-carrier.carrier-no.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceCarrier.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-carrier.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(reinsuranceCarrier.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${reinsuranceCarrier.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-carrier.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceCarrier.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-carrier.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceCarrier.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-carrier.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceCarrier.effectiveDate == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceCarrier.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
