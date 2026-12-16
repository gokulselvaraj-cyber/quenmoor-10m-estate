<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-inspection-search: storage inspection when the surveyor report arrives --%>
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
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(storageInspection.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(storageInspection.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${storageInspection.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-inspection.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageInspection.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-inspection.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageInspection.sumInsured == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageInspection.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageInspection.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-inspection.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageInspection.inspectionNo == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageInspection.inspectionNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(storageInspection.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:choose>
    <c:when test="${storageInspection.vesselName == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageInspection.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageInspection.cargoClass == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageInspection.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageInspection.vesselName == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageInspection.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageInspection.remarks gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-inspection.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${storageInspection.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-inspection.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(storageInspection.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(storageInspection.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${storageInspection.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-inspection.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${storageInspection.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-inspection.treaty-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
