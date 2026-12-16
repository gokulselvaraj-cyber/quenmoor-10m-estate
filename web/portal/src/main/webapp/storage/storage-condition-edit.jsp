<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-condition-edit: storage condition for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Condition" />
</jsp:include>
<div class="qnm-page qnm-storage-condition">
  <h1>Storage Condition</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Condition no</th>
      <th>Storage ref</th>
      <th>Lien flag</th>
      <th>Expiry date</th>
      <th>Voyage ref</th>
      <th>Vessel name</th>
      <th>Updated ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageConditionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.conditionNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${storageCondition.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-condition.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageCondition.treatyRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCondition.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="conditionNo">Condition no</label>
    <input type="text" id="conditionNo" name="conditionNo" value="${fn:escapeXml(storageCondition.conditionNo)}" />
    <span class="hint"><fmt:message key="hint.condition-no" /></span>
  </div>
  <c:choose>
    <c:when test="${storageCondition.sumInsured == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCondition.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageCondition.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-condition.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${storageCondition.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-condition.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${storageCondition.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-condition.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageCondition.conditionNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCondition.conditionNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storageCondition.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
