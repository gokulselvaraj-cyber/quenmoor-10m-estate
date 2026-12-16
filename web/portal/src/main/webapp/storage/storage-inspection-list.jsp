<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-inspection-list: storage inspection when the surveyor report arrives --%>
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
  <c:choose>
    <c:when test="${storageInspection.createdTs == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageInspection.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageInspection.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-inspection.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageInspection.cargoClass == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageInspection.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageInspection.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-inspection.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(storageInspection.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${storageInspection.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-inspection.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageInspection.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-inspection.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${storageInspection.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-inspection.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${storageInspection.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-inspection.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageInspection.reserveAmount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageInspection.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageInspection.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-inspection.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${storageInspection.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-inspection.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageInspection.treatyRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageInspection.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="inspectionNo">Inspection no</label>
    <input type="text" id="inspectionNo" name="inspectionNo" value="${fn:escapeXml(storageInspection.inspectionNo)}" />
    <span class="hint"><fmt:message key="hint.inspection-no" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
