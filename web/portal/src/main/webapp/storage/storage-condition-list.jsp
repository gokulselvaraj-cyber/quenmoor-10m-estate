<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-condition-list: storage condition for the nightly close --%>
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
  <c:choose>
    <c:when test="${storageCondition.expiryDate == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCondition.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageCondition.quantity == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCondition.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageCondition.conditionNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-condition.condition-no.notice" />
    </div>
  </c:if>
  <c:if test="${storageCondition.conditionNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-condition.condition-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(storageCondition.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:choose>
    <c:when test="${storageCondition.voyageRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCondition.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageCondition.expiryDate == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCondition.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(storageCondition.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${storageCondition.quantity gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-condition.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${storageCondition.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-condition.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageCondition.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-condition.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(storageCondition.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${storageCondition.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-condition.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${storageCondition.conditionNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-condition.condition-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(storageCondition.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(storageCondition.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${storageCondition.conditionNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-condition.condition-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(storageCondition.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${storageCondition.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-condition.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${storageCondition.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-condition.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(storageCondition.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(storageCondition.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${storageCondition.storageRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-condition.storage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageCondition.storageRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCondition.storageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="conditionNo">Condition no</label>
    <input type="text" id="conditionNo" name="conditionNo" value="${fn:escapeXml(storageCondition.conditionNo)}" />
    <span class="hint"><fmt:message key="hint.condition-no" /></span>
  </div>
  <c:if test="${storageCondition.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-condition.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${storageCondition.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-condition.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${storageCondition.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-condition.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(storageCondition.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${storageCondition.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-condition.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageCondition.voyageRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCondition.voyageRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
