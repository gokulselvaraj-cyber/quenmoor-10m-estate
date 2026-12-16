<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-condition-list: cargo condition when the vessel changes flag --%>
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
  <c:if test="${cargoCondition.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-condition.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${cargoCondition.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-condition.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(cargoCondition.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(cargoCondition.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${cargoCondition.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-condition.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(cargoCondition.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${cargoCondition.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-condition.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoCondition.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-condition.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoCondition.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoCondition.quantity == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoCondition.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoCondition.conditionNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-condition.condition-no.notice" />
    </div>
  </c:if>
  <c:if test="${cargoCondition.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-condition.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoCondition.quantity == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoCondition.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(cargoCondition.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoCondition.createdBy == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoCondition.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoCondition.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-condition.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${cargoCondition.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-condition.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${cargoCondition.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-condition.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoCondition.vesselName == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoCondition.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoCondition.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-condition.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${cargoCondition.cargoRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-condition.cargo-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoCondition.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-condition.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(cargoCondition.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${cargoCondition.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-condition.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${cargoCondition.cargoRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-condition.cargo-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoCondition.expiryDate == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoCondition.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoCondition.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-condition.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${cargoCondition.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-condition.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(cargoCondition.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoCondition.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(cargoCondition.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(cargoCondition.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${cargoCondition.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-condition.expiry-date.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
