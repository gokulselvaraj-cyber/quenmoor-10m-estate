<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-container-summary: storage container so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Container" />
</jsp:include>
<div class="qnm-page qnm-storage-container">
  <h1>Storage Container</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Container no</th>
      <th>Storage ref</th>
      <th>Expiry date</th>
      <th>Created by</th>
      <th>Approved flag</th>
      <th>Vessel name</th>
      <th>Peril code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageContainerList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.containerNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${storageContainer.grossWeightKg == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageContainer.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storageContainer.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${storageContainer.ratePct == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageContainer.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(storageContainer.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(storageContainer.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${storageContainer.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-container.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${storageContainer.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-container.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerNo">Container no</label>
    <input type="text" id="containerNo" name="containerNo" value="${fn:escapeXml(storageContainer.containerNo)}" />
    <span class="hint"><fmt:message key="hint.container-no" /></span>
  </div>
  <c:choose>
    <c:when test="${storageContainer.treatyRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageContainer.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageContainer.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-container.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageContainer.remarks == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageContainer.remarks}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(storageContainer.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${storageContainer.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-container.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${storageContainer.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-container.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageContainer.perilCode == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageContainer.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(storageContainer.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${storageContainer.storageRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageContainer.storageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageContainer.containerNo == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageContainer.containerNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageContainer.createdBy == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageContainer.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageContainer.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-container.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageContainer.ratePct == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageContainer.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(storageContainer.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${storageContainer.containerNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-container.container-no.notice" />
    </div>
  </c:if>
  <c:if test="${storageContainer.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-container.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${storageContainer.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-container.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(storageContainer.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
