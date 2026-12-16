<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-condition-search: storage condition for the nightly close --%>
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
  <c:if test="${storageCondition.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-condition.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${storageCondition.quantity gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-condition.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storageCondition.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${storageCondition.sumInsured == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCondition.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageCondition.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-condition.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageCondition.deductibleAmount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCondition.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageCondition.storageRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-condition.storage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(storageCondition.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(storageCondition.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${storageCondition.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-condition.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${storageCondition.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-condition.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${storageCondition.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-condition.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(storageCondition.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${storageCondition.storageRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-condition.storage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageCondition.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-condition.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageCondition.storageRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-condition.storage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageCondition.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-condition.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${storageCondition.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-condition.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${storageCondition.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-condition.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${storageCondition.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-condition.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageCondition.perilCode == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCondition.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(storageCondition.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(storageCondition.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${storageCondition.cargoClass == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCondition.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageCondition.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-condition.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(storageCondition.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
