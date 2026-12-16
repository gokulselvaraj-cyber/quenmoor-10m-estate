<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-inspection-detail: storage inspection for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Inspection" />
</jsp:include>
<div class="qnm-page qnm-storage-inspection">
  <h1>Storage Inspection</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Inspection no</th>
      <th>Storage ref</th>
      <th>Vessel name</th>
      <th>Sum insured</th>
      <th>Remarks</th>
      <th>Effective date</th>
      <th>Gross amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageInspectionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.inspectionNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${storageInspection.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-inspection.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(storageInspection.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${storageInspection.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-inspection.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${storageInspection.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-inspection.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(storageInspection.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(storageInspection.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${storageInspection.cargoClass == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageInspection.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageInspection.inspectionNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-inspection.inspection-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(storageInspection.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${storageInspection.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-inspection.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageInspection.storageRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageInspection.storageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="inspectionNo">Inspection no</label>
    <input type="text" id="inspectionNo" name="inspectionNo" value="${fn:escapeXml(storageInspection.inspectionNo)}" />
    <span class="hint"><fmt:message key="hint.inspection-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(storageInspection.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(storageInspection.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${storageInspection.treatyRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-inspection.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storageInspection.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(storageInspection.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${storageInspection.storageRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-inspection.storage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageInspection.inspectionNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-inspection.inspection-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageInspection.inspectionNo == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageInspection.inspectionNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageInspection.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-inspection.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${storageInspection.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-inspection.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageInspection.treatyRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageInspection.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageInspection.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-inspection.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(storageInspection.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${storageInspection.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-inspection.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="inspectionNo">Inspection no</label>
    <input type="text" id="inspectionNo" name="inspectionNo" value="${fn:escapeXml(storageInspection.inspectionNo)}" />
    <span class="hint"><fmt:message key="hint.inspection-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(storageInspection.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
