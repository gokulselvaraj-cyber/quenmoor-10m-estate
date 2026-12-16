<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- reinsurance-rate-search: reinsurance rate so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Reinsurance Rate" />
</jsp:include>
<div class="qnm-page qnm-reinsurance-rate">
  <h1>Reinsurance Rate</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Rate no</th>
      <th>Reinsurance ref</th>
      <th>Expiry date</th>
      <th>Peril code</th>
      <th>Cancelled flag</th>
      <th>Surveyor ref</th>
      <th>Sum insured</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${reinsuranceRateList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.rateNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${reinsuranceRate.rateNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-rate.rate-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="rateNo">Rate no</label>
    <input type="text" id="rateNo" name="rateNo" value="${fn:escapeXml(reinsuranceRate.rateNo)}" />
    <span class="hint"><fmt:message key="hint.rate-no" /></span>
  </div>
  <c:if test="${reinsuranceRate.rateNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-rate.rate-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(reinsuranceRate.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${reinsuranceRate.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-rate.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceRate.reinsuranceRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-rate.reinsurance-ref.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceRate.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-rate.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceRate.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-rate.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(reinsuranceRate.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(reinsuranceRate.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(reinsuranceRate.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceRate.sumInsured == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceRate.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceRate.cancelledFlag == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceRate.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceRate.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-rate.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceRate.sumInsured == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceRate.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(reinsuranceRate.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${reinsuranceRate.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-rate.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceRate.reinsuranceRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-rate.reinsurance-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(reinsuranceRate.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(reinsuranceRate.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${reinsuranceRate.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-rate.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceRate.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-rate.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(reinsuranceRate.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(reinsuranceRate.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${reinsuranceRate.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-rate.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceRate.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-rate.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceRate.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-rate.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(reinsuranceRate.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceRate.surveyorRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceRate.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(reinsuranceRate.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${reinsuranceRate.createdBy == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceRate.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceRate.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-rate.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceRate.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-rate.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceRate.surveyorRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceRate.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceRate.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-rate.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceRate.expiryDate == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceRate.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${reinsuranceRate.rateNo == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceRate.rateNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceRate.rateNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="reinsurance-rate.rate-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
