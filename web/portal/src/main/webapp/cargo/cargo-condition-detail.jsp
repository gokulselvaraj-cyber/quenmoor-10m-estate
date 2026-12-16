<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-condition-detail: cargo condition for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Condition" />
</jsp:include>
<div class="qnm-page qnm-cargo-condition">
  <h1>Cargo Condition</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Condition no</th>
      <th>Cargo ref</th>
      <th>Container count</th>
      <th>Created ts</th>
      <th>Created by</th>
      <th>Sum insured</th>
      <th>Voyage ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoConditionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.conditionNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(cargoCondition.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoCondition.createdBy == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoCondition.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoCondition.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-condition.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(cargoCondition.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoCondition.vesselName == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoCondition.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoCondition.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-condition.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoCondition.conditionNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoCondition.conditionNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoCondition.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-condition.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoCondition.vesselName == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoCondition.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoCondition.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-condition.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${cargoCondition.quantity gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-condition.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoCondition.lienFlag == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoCondition.lienFlag}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
