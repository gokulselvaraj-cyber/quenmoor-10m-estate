<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-cession-detail: fleet cession ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Cession" />
</jsp:include>
<div class="qnm-page qnm-fleet-cession">
  <h1>Fleet Cession</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Cession no</th>
      <th>Fleet ref</th>
      <th>Gross weight kg</th>
      <th>Cancelled flag</th>
      <th>Approved flag</th>
      <th>Port of loading</th>
      <th>Created ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetCessionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.cessionNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${fleetCession.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-cession.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetCession.fleetRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCession.fleetRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(fleetCession.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetCession.treatyRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCession.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetCession.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-cession.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(fleetCession.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${fleetCession.treatyRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-cession.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(fleetCession.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(fleetCession.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(fleetCession.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${fleetCession.fleetRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-cession.fleet-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCession.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-cession.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetCession.grossAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetCession.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(fleetCession.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${fleetCession.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-cession.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCession.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-cession.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${fleetCession.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-cession.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(fleetCession.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${fleetCession.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-cession.gross-weight-kg.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
